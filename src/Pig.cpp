#include "Pig.h"
#include <cmath>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/object.hpp>
#include "Player.h"
#include <godot_cpp/classes/scene_tree.hpp>


using namespace godot;

void Pig::_bind_methods() {
 ClassDB::bind_method(D_METHOD("_on_atac_body_entered", "body"), &Pig::_on_atac_body_entered);
 ClassDB::bind_method(D_METHOD("_on_atac_body_exited", "body"), &Pig::_on_atac_body_exited);
 ClassDB::bind_method(D_METHOD("damage_enemy", "damage", "source"), &Pig::damage_enemy);
ClassDB::bind_method(D_METHOD("_on_animation_finished"), &Pig::_on_animation_finished);

 //ClassDB::bind_method(D_METHOD("dead"), &Pig::dead);
}

void Pig::set_facing_dir(double dir_x) {
    if (std::abs(dir_x) <= 0.001) {
        return;
    }

    mirar_derecha = dir_x > 0.0;
    if (anim_sprite != nullptr) {
        anim_sprite->set_flip_h(!mirar_derecha);
    }
    if (anim_sprite == nullptr) {
        return;
    }

    const bool is_skeleton = is_in_group("Skeleton");
    const StringName current_anim = anim_sprite->get_animation();
    const bool is_attack_anim = atacando || (current_anim == StringName("attack"));

    // En tu código: mirar_derecha == true => flip_h == false; mirar_derecha == false => flip_h == true
    anim_sprite->set_flip_h(!mirar_derecha);

    // Ajusta estos valores en píxeles según cómo quede centrado el cuerpo del esqueleto/cerdo
    double offset_x = 0.0;
    double offset_y = 0.0;

    if (is_skeleton) {
        if (is_attack_anim) {
            // Desplazamiento horizontal cuando el esqueleto está en "attack" para mantener el cuerpo centrado
            offset_x = mirar_derecha ? 8.0 : -8.0;
            offset_y = -2.5;
        } else {
            // Centrado normal para idle / walk / Hit / Dead
            offset_x = -1.5;
            offset_y = 0.0;
        }
    } else if (is_in_group("undead") ) {
        if (current_anim == StringName("Dead")) {
            offset_x = mirar_derecha ? 7.0 : -7.0;
        } else {
            offset_x = 0.0;
            offset_y = 0.0;
        }
    }

    // Puedes usar set_offset(...) o set_position(...); set_offset es ideal para centrar el dibujo sin mover el nodo
    anim_sprite->set_offset(Vector2(offset_x, offset_y));
    // En Pig::_ready()
    // UtilityFunctions::print("valor del hitbox_base_x: " + String::num(hitbox_base_x));
    Vector2 pos = hitbox_area->get_position();
    pos.x = mirar_derecha ? 0.0 : -45.2;
    hitbox_area->set_position(pos);
    detection_area->set_position(pos);

}


void Pig::detectar(Vector2 &vel) {

  if (ray_right == nullptr) {
        ray_right = get_node<RayCast2D>(NodePath("right"));
    }
    if (ray_left == nullptr) {
        ray_left = get_node<RayCast2D>(NodePath("left"));
    }
    if (anim_sprite == nullptr) {
        anim_sprite = get_node<AnimatedSprite2D>(NodePath("AnimatedSprite2D"));
    }

    bool vio_derecha = false;
    bool vio_izquierda = false;

    if (ray_right != nullptr && ray_right->is_colliding()) {
        Node *obj = Object::cast_to<Node>(ray_right->get_collider());
        if (obj != nullptr && obj->is_in_group("Player")) {
            vio_derecha = true;
        }
    }

    if (ray_left != nullptr && ray_left->is_colliding()) {
        Node *obj = Object::cast_to<Node>(ray_left->get_collider());
        if (obj != nullptr && obj->is_in_group("Player")) {
            vio_izquierda = true;
        }
    }
    
    if (vio_derecha) {
        perseguir = true;
        set_facing_dir(1.0);
        if (!atacando) {
            vel.x = VEL_PERSEGUIR;
        }
    } else if (vio_izquierda) {
        perseguir = true;
        set_facing_dir(-1.0);
        if (!atacando) {
            vel.x = -VEL_PERSEGUIR;
        }
    } else {
        perseguir = false;
    }
}
void Pig::_ready() {
   if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    if(is_in_group("Skeleton"))
    {   
        UtilityFunctions::print("Skeleton");
        ATTACK_HITBOX_START_TIME = 1.4f;

    }
    

    anim_sprite = get_node<AnimatedSprite2D>(NodePath("AnimatedSprite2D"));
    detection_area = get_node<Area2D>(NodePath("DetectionArea"));
    hitbox_area = get_node<Area2D>(NodePath("HitboxArea"));
    hitbox_shape = get_node<CollisionShape2D>(NodePath("HitboxArea/CollisionShape2D"));
    ray_right = get_node<RayCast2D>(NodePath("right"));
    ray_left = get_node<RayCast2D>(NodePath("left"));

    // Inicia el golpe desactivado hasta que termine la animación "attack"
    if (hitbox_shape != nullptr) {
        hitbox_shape->set_deferred("disabled", true);
    }

    if (anim_sprite != nullptr) {
        Callable cb(this, "_on_animation_finished");
        if (!anim_sprite->is_connected("animation_finished", cb)) {
            anim_sprite->connect("animation_finished", cb);
        }
    }
        if (anim_sprite != nullptr) {
    Ref<Shader> hit_shader;
    hit_shader.instantiate();
    hit_shader->set_code(R"(
        shader_type canvas_item;

        uniform float flash_intensity : hint_range(0.0, 1.0) = 0.0;
        uniform vec4 flash_color : source_color = vec4(1.0, 1.0, 1.0, 1.0);

        void fragment() {
            vec4 tex_color = texture(TEXTURE, UV);
            vec3 mixed_rgb = mix(tex_color.rgb, flash_color.rgb, flash_intensity);
            COLOR = vec4(mixed_rgb, tex_color.a);
        }
    )");

    flash_material.instantiate();
    flash_material->set_shader(hit_shader);
    flash_material->set_shader_parameter("flash_intensity", 0.0);
    flash_material->set_shader_parameter("flash_color", Color(1.0, 1.0, 1.0, 1.0));

    anim_sprite->set_material(flash_material);
    }
    patrulla_inicio_x = get_global_position().x;

    if (detection_area != nullptr) {
    Callable enter_cb(this, "_on_atac_body_entered");
    if (!detection_area->is_connected("body_entered", enter_cb)) {
        detection_area->connect("body_entered", enter_cb);
    }

    Callable exit_cb(this, "_on_atac_body_exited");
    if (!detection_area->is_connected("body_exited", exit_cb)) {
        detection_area->connect("body_exited", exit_cb);
    }
}

    Vector2 vel = get_velocity();
    vel.x = -PIG_RUN_SPEED;
    set_facing_dir(-1.0);
    set_velocity(vel);

    if (anim_sprite != nullptr) {
        anim_sprite->play("idle");
    } else {
        UtilityFunctions::push_warning("No se encontró el nodo hijo AnimatedSprite2D en Pig.");
    }
}
void Pig::damage_enemy(int damage, Node2D *source) {
 if (is_dead) {
        return;
    }

    health -= damage;
    if (health <= 0) {
        health = 0;
        is_dead = true;
        atacando = false;
        hitbox_window_active = false;
        hitbox_activated_this_attack = false;
        attack_elapsed_timer = 0.0f;
        hitbox_active_timer = 0.0f;
        if (hitbox_shape != nullptr) {
            hitbox_shape->set_deferred("disabled", true);
        }

        if (anim_sprite != nullptr) {
            anim_sprite->play("Dead");
        }

        if (get_tree() != nullptr && get_tree()->get_current_scene() != nullptr) {
            Player *player = Object::cast_to<Player>(
                get_tree()->get_current_scene()->find_child("Player", true, false)
            );
            if (player != nullptr) {
                player->add_score(100);
            }
        }
        return;
    }
    trigger_hit_flash(0.12);
    hit_enemy(source);
}

void Pig::trigger_hit_flash(double duration) {
    flash_timer = duration;
    if (flash_material.is_valid()) {
        flash_material->set_shader_parameter("flash_intensity", 1.0);
    }
}

void Pig::update_hit_flash(double delta) {
    if (flash_timer <= 0.0) {
        return;
    }

    flash_timer -= delta;
    if (flash_timer <= 0.0) {
        flash_timer = 0.0;
        if (flash_material.is_valid()) {
            flash_material->set_shader_parameter("flash_intensity", 0.0);
        }
    }
}

void Pig::hit_enemy(Node2D *source) {
    if (atacando) {
        return;
    }

    is_hit = true;
    atacando = false;
    hitbox_window_active = false;
    hitbox_activated_this_attack = false;
    attack_elapsed_timer = 0.0f;
    hitbox_active_timer = 0.0f;
    attack_cooldown_timer = 0.0f;
    if (hitbox_shape != nullptr) {
        hitbox_shape->set_deferred("disabled", true);
    }

    double knockback_x = 50.0;
   // double knockback_y = -180.0;
    double dir_x = 0.0;

    if (source != nullptr) {
        double enemy_x = get_global_position().x;
        double source_x = source->get_global_position().x;
        dir_x = (source_x > enemy_x) ? -1.0 : 1.0;
    } else if (anim_sprite != nullptr) {
        dir_x = anim_sprite->is_flipped_h() ? 1.0 : -1.0;
    }

    set_velocity(Vector2(dir_x * knockback_x, 0.0));

    if (anim_sprite != nullptr) {
        anim_sprite->play("Hit");
    }
}
// 4. En _on_animation_finished()

void Pig::_physics_process(double delta) {
 if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    update_hit_flash(delta);   

    Vector2 vel = get_velocity();
    //vel.y += GRAVEDAD;

    if (!is_on_floor()) {
        vel += get_gravity() * delta;
    }

    if (is_dead) {
        vel.x = 0.0;
        set_velocity(vel);
        move_and_slide();
        return;
    }

    if (is_hit) {
        set_velocity(vel);
        move_and_slide();
        return;
    }

    if (hitbox_window_active) {
        hitbox_active_timer -= static_cast<float>(delta);
        if (hitbox_active_timer <= 0.0f) {
            hitbox_window_active = false;
            hitbox_active_timer = 0.0f;
            if (hitbox_shape != nullptr) {
                hitbox_shape->set_deferred("disabled", true);
            }
            attack_cooldown_timer = ATTACK_COOLDOWN_DURATION;
        }
    }

    if (attack_cooldown_timer > 0.0f) {
        attack_cooldown_timer -= static_cast<float>(delta);
        if (attack_cooldown_timer <= 0.0f) {
            attack_cooldown_timer = 0.0f;

            player_in_atac_area = false;
            if (detection_area != nullptr) {
                TypedArray<Node2D> bodies = detection_area->get_overlapping_bodies();
                for (int i = 0; i < bodies.size(); ++i) {
                    Node *body = Object::cast_to<Node>(bodies[i]);
                    if (body != nullptr && body->is_in_group("Player")) {
                        player_in_atac_area = true;
                        break;
                    }
                }
            }
            start_attack_if_needed();
        }
    }

    if (atacando && !hitbox_activated_this_attack) {
        attack_elapsed_timer += static_cast<float>(delta);
        if (attack_elapsed_timer >= ATTACK_HITBOX_START_TIME) {
            hitbox_activated_this_attack = true;
            if (hitbox_shape != nullptr) {
                hitbox_shape->set_deferred("disabled", false);
                hitbox_window_active = true;
                hitbox_active_timer = HITBOX_ACTIVE_DURATION;

                if (player_node != nullptr && player_node->is_in_group("Player")) {
                    Player *player = Object::cast_to<Player>(player_node);
                    if (player != nullptr) {
                        player->HitPlayer();
                    }
                }
            }
        }
    }

    detectar(vel);

    if (atacando) {
        vel.x = 0.0;
        set_facing_dir(mirar_derecha ? 1.0 : -1.0);
    } else if (perseguir) {
        vel.x = mirar_derecha ? VEL_PERSEGUIR : -VEL_PERSEGUIR;
        set_facing_dir(mirar_derecha ? 1.0 : -1.0);
    } else {
        const double x = get_global_position().x;
        const double limite_derecho = patrulla_inicio_x + DISTANCIA_PATRULLA;
        const double limite_izquierdo = patrulla_inicio_x - DISTANCIA_PATRULLA;

        if (is_on_wall() ||
            (mirar_derecha && x >= limite_derecho) ||
            (!mirar_derecha && x <= limite_izquierdo)) {
            set_facing_dir(mirar_derecha ? -1.0 : 1.0);
        }

        vel.x = mirar_derecha ? PIG_RUN_SPEED : -PIG_RUN_SPEED;

        set_facing_dir(mirar_derecha ? 1.0 : -1.0);
    }
    if (anim_sprite != nullptr && !atacando && !is_hit && !is_dead) {
        StringName current_anim = anim_sprite->get_animation();
        bool esta_en_anim_puntual = (current_anim == StringName("attack") || current_anim == StringName("Hit") ||current_anim == StringName("Dead"));

        if (!esta_en_anim_puntual) {
            // Cambia "walk" por el nombre exacto de tu animación de caminar en SpriteFrames
            if (std::abs(vel.x) > 1.0 && current_anim != StringName("walk")) {
                anim_sprite->play("walk");
            } else if (std::abs(vel.x) <= 1.0 && current_anim != StringName("idle")) {
                anim_sprite->play("idle");
            }
        }
    }

    set_velocity(vel);
    move_and_slide();
}
void Pig::_on_atac_body_entered(Node *body) {
    player_node = body; // Guarda la referencia al nodo del jugador
   if (body == nullptr || is_hit || is_dead) {
        return;
    }

    if (body->is_in_group("Player")) {
        player_in_atac_area = true;
        start_attack_if_needed();
    }
}

void Pig::_on_atac_body_exited(Node *body) {
   if (body == nullptr) {
        return;
    }

    if (body->is_in_group("Player")) {
        player_in_atac_area = false;
        player_node = nullptr; // Limpia la referencia al nodo del jugador cuando sale del área de ataque
        if (!atacando && !hitbox_window_active) {
            if (anim_sprite == nullptr) {
                anim_sprite = get_node<AnimatedSprite2D>(NodePath("AnimatedSprite2D"));
            }
            if (anim_sprite != nullptr && !is_hit && !is_dead) {
                anim_sprite->play("idle");
            }
        }
    }
}
void Pig::_on_animation_finished() {
  if (anim_sprite == nullptr) {
        return;
    }

    StringName anim_name = anim_sprite->get_animation();
   if (anim_name == StringName("Hit") && !is_dead) {
        is_hit = false;

        player_in_atac_area = false;
        if (detection_area != nullptr) {
            TypedArray<Node2D> bodies = detection_area->get_overlapping_bodies();
            for (int i = 0; i < bodies.size(); ++i) {
                Node *body = Object::cast_to<Node>(bodies[i]);
                if (body != nullptr && body->is_in_group("Player")) {
                    player_in_atac_area = true;
                    break;
                }
            }
        }

        anim_sprite->play("idle");
        start_attack_if_needed();
    } else if (anim_name == StringName("Dead")) {
        queue_free();
    } else if (anim_name == StringName("attack")) {
        atacando = false;
        if (anim_sprite != nullptr && !is_dead && !is_hit) {
            anim_sprite->play("idle");
        }
        if (hitbox_activated_this_attack && !hitbox_window_active &&
            attack_cooldown_timer <= 0.0f) {
            start_attack_if_needed();
        }
    }

}

void Pig::start_attack_if_needed() {
    if (is_dead || is_hit || atacando || hitbox_window_active || attack_cooldown_timer > 0.0f || !player_in_atac_area) {
        return;
    }

    atacando = true;
    attack_elapsed_timer = 0.0f;
    hitbox_activated_this_attack = false;
    if (anim_sprite == nullptr) {
        anim_sprite = get_node<AnimatedSprite2D>(NodePath("AnimatedSprite2D"));
    }
    if (anim_sprite != nullptr) {
    set_facing_dir(mirar_derecha ? 1.0 : -1.0);
        anim_sprite->play("attack");
    }
}