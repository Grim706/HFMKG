#include "BossBase.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>


VARIANT_ENUM_CAST(BossBase::State);

namespace godot {

BossBase::BossBase() {
    current_state = STATE_IDLE;
    attack_timer = 0.0;
    has_hit_this_attack = false;
}

BossBase::~BossBase() {
}

void BossBase::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_state", "new_state"), &BossBase::set_state);
    ClassDB::bind_method(D_METHOD("take_damage", "amount"), &BossBase::take_damage);
    ClassDB::bind_method(D_METHOD("damage_enemy", "damage", "source"), &BossBase::damage_enemy);
    ClassDB::bind_method(D_METHOD("_on_detection_body_entered", "body"), &BossBase::_on_detection_body_entered);
    ClassDB::bind_method(D_METHOD("_on_detection_body_exited", "body"), &BossBase::_on_detection_body_exited);

    ClassDB::bind_method(D_METHOD("set_move_speed", "p_speed"), &BossBase::set_move_speed);
    ClassDB::bind_method(D_METHOD("get_move_speed"), &BossBase::get_move_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "move_speed"), "set_move_speed", "get_move_speed");

    ClassDB::bind_method(D_METHOD("set_gravity", "p_gravity"), &BossBase::set_gravity);
    ClassDB::bind_method(D_METHOD("get_gravity"), &BossBase::get_gravity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "gravity"), "set_gravity", "get_gravity");

   // ClassDB::bind_method(D_METHOD("set_attack_range", "p_range"), &BossBase::set_attack_range);
 //   ClassDB::bind_method(D_METHOD("get_attack_range"), &BossBase::get_attack_range);
   // ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "attack_range"), "set_attack_range", "get_attack_range");

    ClassDB::bind_method(D_METHOD("set_max_hp", "p_hp"), &BossBase::set_max_hp);
    ClassDB::bind_method(D_METHOD("get_max_hp"), &BossBase::get_max_hp);
    
    ClassDB::bind_method(D_METHOD("_on_animation_finished"), &BossBase:: _on_animation_finished);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "max_hp"), "set_max_hp", "get_max_hp");

    BIND_ENUM_CONSTANT(STATE_IDLE);
    BIND_ENUM_CONSTANT(STATE_CHASE);
    BIND_ENUM_CONSTANT(STATE_ATTACK);
    BIND_ENUM_CONSTANT(STATE_HURT);
    BIND_ENUM_CONSTANT(STATE_DEAD);
    
}

void BossBase::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    if (!projectile_scene_path.is_empty()) {
    String ruta = String(projectile_scene_path);
    projectile_scene = ResourceLoader::get_singleton()->load(ruta);
    }
    
    anim_sprite = Object::cast_to<AnimatedSprite2D>(get_node_or_null("AnimatedSprite2D"));
    detection_area = Object::cast_to<Area2D>(get_node_or_null("Vision"));
    attack_area = Object::cast_to<Area2D>(get_node_or_null("Hitbox"));
    melee_range_area = Object::cast_to<Area2D>(get_node_or_null("MeleeRangeArea"));
    ranged_range_area = Object::cast_to<Area2D>(get_node_or_null("RangedRangeArea"));
    sfx_attack = Object::cast_to<AudioStreamPlayer2D>(get_node_or_null("sfxbossattack"));
    sfx_cast   = Object::cast_to<AudioStreamPlayer2D>(get_node_or_null("sfxbosscast"));
    sfx_hit    = Object::cast_to<AudioStreamPlayer2D>(get_node_or_null("sfxbosshit"));
    sfx_dead   = Object::cast_to<AudioStreamPlayer2D>(get_node_or_null("sfxbossdead"));
    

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

    // En BossBase::_ready() (después de obtener attack_area)
    melee_hitbox_shape = nullptr;
    if (attack_area != nullptr) {
         melee_hitbox_shape = Object::cast_to<CollisionShape2D>(attack_area->get_node_or_null("CollisionShape2D"));

        if (melee_hitbox_shape != nullptr) {
            melee_hitbox_shape->set_deferred("disabled", true);
           //  UtilityFunctions::print("SI se encontró CollisionShape2D en attack_area");
        }else{
           //// UtilityFunctions::print("No se encontró CollisionShape2D en attack_area");
        }
    }else{
       // UtilityFunctions::print("No se encontró attack_area");
    }
    if (detection_area != nullptr) {
        Callable entered_cb(this, "_on_detection_body_entered");
        Callable exited_cb(this, "_on_detection_body_exited");
        if (!detection_area->is_connected("body_entered", entered_cb)) {
            detection_area->connect("body_entered", entered_cb);
        }
        if (!detection_area->is_connected("body_exited", exited_cb)) {
            detection_area->connect("body_exited", exited_cb);
        }
    }

   // attack_queue.push_back(1);
   // attack_queue.push_back(2);
}
void BossBase::trigger_hit_flash(double duration) {
    flash_timer = duration;
    if (flash_material.is_valid()) {
        flash_material->set_shader_parameter("flash_intensity", 1.0);
    }
}

void BossBase::update_hit_flash(double delta) {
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

void BossBase::clear_hit_flash() {
    flash_timer = 0.0;
    if (flash_material.is_valid()) {
        flash_material->set_shader_parameter("flash_intensity", 0.0);
    }
}

bool BossBase::is_body_in_area(Area2D *area, Node2D *body) const {
    if (area == nullptr || body == nullptr) {
        return false;
    }
    TypedArray<Node2D> bodies = area->get_overlapping_bodies();
    for (int i = 0; i < bodies.size(); i++) {
        Node2D *overlap_body = Object::cast_to<Node2D>(bodies[i]);
        if (overlap_body == body) {
         
            return true;
        }
    }
    return false;
}

void BossBase::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    update_hit_flash(delta);    
    if (ranged_cooldown_timer > 0.0) {
        ranged_cooldown_timer -= delta;
    }
    if (melee_cooldown_timer > 0.0) {
        melee_cooldown_timer -= delta;
    }
    switch (current_state) {
        case STATE_IDLE:
            update_idle(delta);
            break;
        case STATE_CHASE:
            update_chase(delta);
            break;
        case STATE_ATTACK:
            update_attack(delta);
            break;
        case STATE_HURT:
            update_hurt(delta);
            break;
        case STATE_DEAD:
            update_dead(delta);
            break;
        default:
            break;
    }
}

void BossBase::set_state(int new_state) {
    if (current_state == new_state) {
        return;
    }
    if (current_state == STATE_ATTACK && current_attack == ATTACK_MELEE) {
        melee_cooldown_timer = melee_cooldown;
    }
    current_state = new_state;
   

    if (current_state == STATE_ATTACK) {
        attack_timer = 0.0;
        has_hit_this_attack = false;
        /*
        if (attack_queue.is_empty()) {
            attack_queue.push_back(1);
            attack_queue.push_back(2);
        }
        int next_pattern = attack_queue.pop_front();
        attack_queue.push_back(next_pattern);*/
    }

    if (anim_sprite != nullptr) {

      melee_hitbox_active = false;
       melee_hitbox_shape->set_deferred("disabled", true);
        Ref<SpriteFrames> frames = anim_sprite->get_sprite_frames();
        if (frames.is_valid()) {
            switch (current_state) {
                case STATE_IDLE:
                    if (frames->has_animation("idle")) {
                        anim_sprite->play("idle");
                    }
                    break;
                case STATE_CHASE:
                    if (frames->has_animation("walk")) {
                        anim_sprite->play("walk");
                    } else if (frames->has_animation("run")) {
                        anim_sprite->play("run");
                    }
                    break;
                case STATE_ATTACK:
                    if (current_attack == ATTACK_RANGED && frames->has_animation("Cast")) {
                            play_sfx(sfx_cast);
                            anim_sprite->play("Cast");
                        } else if (current_attack == ATTACK_MELEE && frames->has_animation("Atack")) {
                            play_sfx(sfx_attack, 0.96f, 1.04f);
                            anim_sprite->play("Atack");
                        } 
                        break;
                case STATE_HURT:
                    if (frames->has_animation("Hit")) {
                        anim_sprite->play("Hit");
                    }
                    break;
                case STATE_DEAD:
                    if (frames->has_animation("Dead")) {
                        anim_sprite->play("Dead");

                    }
                    break;
                default:
                    break;
            }
        }
    }
}

void BossBase::update_idle(double delta) {
    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    } else {
        vel.x = 0.0;
    }
    set_velocity(vel);
    move_and_slide();

    if (target != nullptr) {
        set_state(STATE_CHASE);
    }
}

void BossBase::update_chase(double delta) {
    if (target == nullptr) {
        set_state(STATE_IDLE);
        return;
    }

    Vector2 to_target = target->get_global_position() - get_global_position();
    double dir_x = (to_target.x >= 0.0) ? 1.0 : -1.0;

    if (anim_sprite != nullptr && Math::abs(to_target.x) > 4.0) {
        set_facing_dir(dir_x);
    }else if (anim_sprite != nullptr && Math::abs(to_target.x) < 4.0) {
        set_facing_dir(0.0);
    }

    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    }

    bool in_melee = is_body_in_area(melee_range_area, target);
    bool in_ranged = is_body_in_area(ranged_range_area, target);

    // Prioridad 1: si está en rango cuerpo a cuerpo, ataca de cerca
    if (in_melee && melee_cooldown_timer <= 0.0) {
        vel.x = 0.0;
        set_velocity(vel);
        move_and_slide();
        current_attack = ATTACK_MELEE;
        set_state(STATE_ATTACK);
        return;
    }

    // Prioridad 2: si está en rango a distancia y el cooldown lo permite, lanza ataque remoto
    if (in_ranged && ranged_cooldown_timer <= 0.0 && projectile_scene.is_valid()) {
        vel.x = 0.0;
        set_velocity(vel);
        move_and_slide();
        current_attack = ATTACK_RANGED;
        set_state(STATE_ATTACK);
        return;
    }
    
    // Si no ataca ahora mismo, persigue al jugador
    vel.x = dir_x * move_speed;
    set_velocity(vel);
    move_and_slide();
}

// Helpers sugeridos para simplificar BossBase
void BossBase::apply_gravity_and_move(double delta, double vel_x) {
    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    } else if (vel.y > 0.0) {
        vel.y = 0.0;
    }
    vel.x = vel_x;
    set_velocity(vel);
    move_and_slide();
}


void BossBase::finish_attack() {
    attack_timer = 0.0;
    has_hit_this_attack = false;
    set_state(target != nullptr ? STATE_CHASE : STATE_IDLE);
    current_attack = ATTACK_NONE;
}

void BossBase::set_facing_dir(double dir_x) {
    if (anim_sprite == nullptr || Math::abs(dir_x) <= 0.001) {
        return;
    }

    bool face_left = dir_x > 0.0;
    anim_sprite->set_flip_h(face_left);

    // Ajusta flip_offset_x según cuánto esté desfasado el cuerpo dentro del frame ancho
    double flip_offset_x = 68.56; // Cámbialo al valor en px que encaje en tu sprite
    Vector2 current_offset = anim_sprite->get_offset();
    current_offset.x = face_left ? flip_offset_x : 0.0;
    anim_sprite->set_offset(current_offset);

    // Si tu Hitbox está desplazado en X, gíralo también hacia el lado donde mira
 // Si en la escena original (face_left == false) el área está a la izquierda (x negativa):
    if (attack_area != nullptr) {
        Vector2 atk_pos = attack_area->get_position();
        double base_x = Math::abs(atk_pos.x);
        atk_pos.x = face_left ? 128 : 0.0;
        attack_area->set_position(atk_pos);
    }
    if (melee_range_area != nullptr) {
        Vector2 m_pos = melee_range_area->get_position();
        double base_x = Math::abs(m_pos.x);
        m_pos.x = face_left ? 138 : 10.0;
        melee_range_area->set_position(m_pos);
    }
}
void BossBase::update_attack(double delta) {
    apply_gravity_and_move(delta, 0.0);
    attack_timer += delta;

    if (current_attack == ATTACK_MELEE) {
        if (melee_hitbox_shape != nullptr) {
            if (!melee_hitbox_active && attack_timer >= melee_hitbox_start_time) {
                melee_hitbox_shape->set_deferred("disabled", false);
                melee_hitbox_active = true;
            }
            if (melee_hitbox_active && attack_timer >= melee_hitbox_end_time) {
                melee_hitbox_shape->set_deferred("disabled", true);
                melee_hitbox_active = false;
            }
        }

        // Asegúrate de que melee_hit_time sea ligeramente mayor que melee_hitbox_start_time
        if (!has_hit_this_attack && attack_timer >= melee_hit_time) {
            apply_attack_damage_to_overlapping();
            has_hit_this_attack = true;
        }

        if (attack_timer >= melee_duration) {
            if (melee_hitbox_shape != nullptr) {
                melee_hitbox_shape->set_deferred("disabled", true);
            }
            melee_hitbox_active = false;
            finish_attack();
        }
        return;
    }

    if (current_attack == ATTACK_RANGED) {
        bool spawn_ready = false;
        if (anim_sprite != nullptr && anim_sprite->get_sprite_frames().is_valid() &&
            anim_sprite->get_animation() == StringName("Cast")) {
            spawn_ready = (anim_sprite->get_frame() >= 7) || (attack_timer >= ranged_spawn_time);
        } else {
            spawn_ready = (attack_timer >= ranged_spawn_time);
        }

        if (!has_hit_this_attack && spawn_ready) {
            spawn_ranged_attack();
            has_hit_this_attack = true;
            ranged_cooldown_timer = ranged_cooldown;
        }

        if (attack_timer >= ranged_duration) {
            finish_attack();
        }
        return;
    }

    finish_attack();
}
void BossBase::update_hurt(double delta) {
    Vector2 vel = get_velocity();
    /*
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    }*/
    vel.x = 0.0;
    set_velocity(vel);
    move_and_slide();

    attack_timer += delta;
    if (attack_timer >= 0.6) {
        attack_timer = 0.0;
        set_state(target != nullptr ? STATE_CHASE : STATE_IDLE);
    }
}

void BossBase::update_dead(double delta) {
    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    }
    vel.x = 0.0;
    set_velocity(vel);
    move_and_slide();
}

void BossBase::apply_attack_damage_to_overlapping() {
    if (attack_area == nullptr) {
        return;
    }
 //    UtilityFunctions::print("se aplicó el ataque a los cuerpos superpuestos en el área de ataque");
    TypedArray<Node2D> bodies = attack_area->get_overlapping_bodies();
    for (int i = 0; i < bodies.size(); i++) {
        Node2D *body = Object::cast_to<Node2D>(bodies[i]);
        if (body != nullptr && body != this && body->has_method("damage_player")) {
           //  UtilityFunctions::print("se inicio el ataque al body: ", body->get_name());
            body->call("damage_player", attack_damage,this);
            body->call("HitPlayer", attack_damage);
        }
    }
}

void BossBase::_on_detection_body_entered(Node *body) {
    if (body == nullptr) {
        return;
    }
   // UtilityFunctions::print("Detection body_entered: ", body->get_name());
    Node2D *body_2d = Object::cast_to<Node2D>(body);
    if (body_2d != nullptr && body_2d != this && body_2d->is_in_group("Player")) {
      //  UtilityFunctions::print("se registro el body: ", body->get_name());
        target = body_2d;
    }
}

void BossBase::_on_detection_body_exited(Node *body) {
    if (body == target) {
        target = nullptr;
    }
}

void BossBase::take_damage(int amount) {
    if (current_state == STATE_DEAD) {
        return;
    }
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        play_sfx(sfx_dead);
        set_state(STATE_DEAD);
    } else {
        play_sfx(sfx_hit, 0.95f, 1.05f);
        attack_timer = 0.0;
        set_state(STATE_HURT);
    }
}

void BossBase::set_move_speed(double p_speed) {
    move_speed = p_speed;
}

double BossBase::get_move_speed() const {
    return move_speed;
}

void BossBase::set_gravity(double p_gravity) {
    gravity = p_gravity;
}

double BossBase::get_gravity() const {
    return gravity;
}

void BossBase::set_max_hp(int p_hp) {
    /*
    max_hp = p_hp;
    if (hp > max_hp) {
        hp = max_hp;
    }
        */
}

int BossBase::get_max_hp() const {
    return 100;
}
void BossBase::spawn_ranged_attack() {
    if (!projectile_scene.is_valid() || get_parent() == nullptr) {
        return;
    }

    Node *inst = projectile_scene->instantiate();
    Node2D *portal = Object::cast_to<Node2D>(inst);
    if (portal == nullptr) {
        if (inst != nullptr) {
            inst->queue_free();
        }
        return;
    }

    Vector2 spawn_pos = get_global_position() + Vector2(0.0, -40.0);
    if (target != nullptr) {
        double offset_y = -18.0; // Sube el portal por encima del jugador
        spawn_pos = target->get_global_position() + Vector2(0.0, offset_y);
    }

    get_parent()->add_child(portal);
    portal->set_global_position(spawn_pos);

    if (portal->has_method("set_damage")) {
        portal->call("set_damage", ranged_damage);
    }
}
void BossBase::damage_enemy(int damage, Node2D *source) {
    if (current_state == STATE_DEAD) {
        return;
    }

    hp -= damage;

    // Siempre apagamos la hitbox de ataque para evitar que quede activa si cambia el estado
    melee_hitbox_active = false;
    if (melee_hitbox_shape != nullptr) {
        melee_hitbox_shape->set_deferred("disabled", true);
    }

    if (hp <= 0) {
        hp = 0;
        clear_hit_flash();
        current_attack = ATTACK_NONE;
        melee_hitbox_active = false;
        attack_timer = 0.0;
        play_sfx(sfx_dead);
        set_state(STATE_DEAD);

        if (get_tree() != nullptr && get_tree()->get_current_scene() != nullptr) {
            Node *player_node = get_tree()->get_current_scene()->find_child("Player", true, false);
            if (player_node != nullptr && player_node->has_method("add_score")) {
                player_node->call("add_score", 500);
            }
        }
       
        return;
    }

    // Knockback suave hacia el lado opuesto al origen del daño
    double knockback_x = 40.0;
    //double knockback_y = -120.0;
    double dir_x = 0.0;
    trigger_hit_flash(flash_duration);
    play_sfx(sfx_hit, 0.95f, 1.05f);
    if (source != nullptr) {
        double boss_x = get_global_position().x;
        double source_x = source->get_global_position().x;
        dir_x = (source_x > boss_x) ? -1.0 : 1.0;
    } else if (anim_sprite != nullptr) {
        dir_x = anim_sprite->is_flipped_h() ? -1.0 : 1.0;
    }

    Vector2 vel = get_velocity();
    vel.x = dir_x * knockback_x;
    if (is_on_floor()) {
        vel.y = 0.0;
    }
    set_velocity(vel);

    // Si prefieres que el golpe no corte su ataque actual, quita estas líneas de estado HURT
    attack_timer = 0.0;
    current_attack = ATTACK_NONE;
   // set_state(STATE_HURT);
}


 void BossBase::_on_animation_finished()
 {
    StringName anim_name = anim_sprite->get_animation();
 
     if (anim_name == StringName("Dead")) {
        queue_free();

    }
}

// boss sfx 
void BossBase::play_sfx(AudioStreamPlayer2D *player, float min_pitch, float max_pitch) {
    if (!player) return;

    if (max_pitch > min_pitch) {
        player->set_pitch_scale(UtilityFunctions::randf_range(min_pitch, max_pitch));
    } else {
        player->set_pitch_scale(1.0f);
    }
    player->stop(); // optional: avoids muddy overlap on rapid hits
    player->play();
}

} // namespace godot