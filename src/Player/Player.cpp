#include "Player.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/typed_array.hpp> 
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/node.hpp> 
 #include <godot_cpp/core/object.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/window.hpp>
#include "GameOverScreen.h"
#include <godot_cpp/classes/tile_map_layer.hpp>
#include <godot_cpp/classes/tile_set.hpp>
#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/tile_map_layer.hpp>
#include <godot_cpp/classes/tile_set.hpp>
#include "SetDePrueba.h"
#include "inventory.h"
#include "PocionVida.h"
#include "PocionVelocidad.h"
#include "PocionInvencibilidad.h"
#include <algorithm>
using namespace godot;

void Player::_bind_methods() {
    ClassDB::bind_method(D_METHOD("damage_player", "damage", "source"), &Player::damage_player);
    ClassDB::bind_method(D_METHOD("_on_hurtbox_area_entered", "area"), &Player::_on_hurtbox_area_entered);

    ClassDB::bind_method(D_METHOD("set_health", "p_health"), &Player::set_health);
    ClassDB::bind_method(D_METHOD("get_health"), &Player::get_health);
    ClassDB::bind_method(D_METHOD("_on_item_used", "item"), &Player::_on_item_used);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "health"), "set_health", "get_health");

    ClassDB::bind_method(D_METHOD("_on_animation_finished"), &Player::_on_animation_finished);
    ClassDB::bind_method(D_METHOD("_on_area_2d_body_entered", "body"), &Player::_on_area_2d_body_entered);
    ClassDB::bind_method(D_METHOD("_on_interact_area_entered", "body"), &Player::_on_interact_area_entered);
    ClassDB::bind_method(D_METHOD("_on_interact_area_exited", "body"), &Player::_on_interact_area_exited);


    ClassDB::bind_method(D_METHOD("set_health_bar_path", "p_path"), &Player::set_health_bar_path);
    ClassDB::bind_method(D_METHOD("get_health_bar_path"), &Player::get_health_bar_path);
    ClassDB::bind_method(D_METHOD("set_proyectil_scene_path", "p_path"), &Player::set_proyectil_scene_path);
    ClassDB::bind_method(D_METHOD("get_proyectil_scene_path"), &Player::get_proyectil_scene_path);

    ClassDB::bind_method(D_METHOD("HitPlayer"), &Player::HitPlayer);
      ClassDB::bind_method(D_METHOD("HitLava"), &Player::HitLava);
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "health_bar_path"), "set_health_bar_path", "get_health_bar_path");
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "proyectil_scene_path"), "set_proyectil_scene_path", "get_proyectil_scene_path");
}

Player::Player() {}
void Player::set_health(int p_health) {
    health = std::max(0, std::min(p_health, MAX_HEALTH));
    actualizar_barra_vida();
}

int Player::get_health() const {
    return health;
}

bool Player::curar(int p_amount) {
    if (is_dead || p_amount <= 0 || health >= MAX_HEALTH) {
        return false;
    }

    set_health(health + p_amount);
    return true;
}

bool Player::aplicar_aumento_velocidad(double p_bonus, double p_duration) {
    if (p_bonus <= 0.0 || p_duration <= 0.0 || is_dead) {
        return false;
    }

    speed_multiplier = 1.0 + p_bonus;
    speed_boost_remaining = p_duration;
    return true;
}

bool Player::aplicar_invencibilidad(double p_duration) {
    if (is_dead || p_duration <= 0.0) {
        return false;
    }

    invincibility_remaining = p_duration;
    return true;
}

void Player::_on_item_used(const Ref<ItemData> &p_item) {
    if (p_item.is_null()) {
        return;
    }

    switch (p_item->get_item_type()) {
        case ItemData::TYPE_HEAL_POTION:
            PocionVida::aplicar(this, p_item);
            break;
        case ItemData::TYPE_SPEED_POTION:
            PocionVelocidad::aplicar(this, p_item);
            break;
        case ItemData::TYPE_INVINCIBILITY_POTION:
            PocionInvencibilidad::aplicar(this, p_item);
            break;
        default:
            break;
    }
}

void Player::set_health_bar_path(const NodePath &p_path) {
    health_bar_path = p_path;
    health_bar = nullptr;
    actualizar_barra_vida();
}

NodePath Player::get_health_bar_path() const {
    return health_bar_path;
}

void Player::actualizar_barra_vida() {
    if (!is_inside_tree()) {
        return;
    }

    if (health_bar == nullptr && !health_bar_path.is_empty()) {
        health_bar = get_node<TextureProgressBar>(health_bar_path);
    }

    if (health_bar != nullptr) {
        health_bar->set_value(static_cast<double>(health));
    }
}
Player::~Player() {}



void Player::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    SceneTree *tree = get_tree();
    Node *scene = tree != nullptr ? tree->get_current_scene() : nullptr;
    Inventory *inventory = scene != nullptr
                               ? Object::cast_to<Inventory>(scene->find_child("Inventory", true, false))
                               : nullptr;
    if (inventory != nullptr) {
        Callable item_used_callback(this, "_on_item_used");
        if (!inventory->is_connected("item_used", item_used_callback)) {
            inventory->connect("item_used", item_used_callback);
        }
    }

    proyectil_scene = ResourceLoader::get_singleton()->load(String(proyectil_scene_path));
    if (!proyectil_scene.is_valid()) {
      //  UtilityFunctions::push_error("Player: no se pudo cargar la escena del proyectil: ", proyectil_scene_path);
    }

    area_collision = get_node<CollisionShape2D>(NodePath("Area2D/CollisionShape2D"));
    
    area_2d = get_node<Area2D>(NodePath("Area2D"));
    if (area_2d != nullptr) {
        Callable cb(this, "_on_area_2d_body_entered");
        if (!area_2d->is_connected("body_entered", cb)) {
            area_2d->connect("body_entered", cb);
        }
    }
    actualizar_barra_vida();
    hurtbox = get_node<Area2D>(NodePath("Hurtbox"));
    if (hurtbox != nullptr) {
        Callable cb(this, "_on_hurtbox_area_entered");
        if (!hurtbox->is_connected("area_entered", cb)) {
            hurtbox->connect("area_entered", cb);
        }
    }
    anim_sprite = get_node<AnimatedSprite2D>(NodePath("AnimatedSprite2D"));
    if (anim_sprite != nullptr) {
    Callable cb(this, "_on_animation_finished");
    if (!anim_sprite->is_connected("animation_finished", cb)) {
        anim_sprite->connect("animation_finished", cb);
    }
    }
    interact_area = get_node<Area2D>(NodePath("InteractArea"));
    if (interact_area != nullptr) {
        Callable entered_cb(this, "_on_interact_area_entered");
        if (!interact_area->is_connected("area_entered", entered_cb)) {
            interact_area->connect("area_entered", entered_cb);
        }

        Callable exited_cb(this, "_on_interact_area_exited");
        if (!interact_area->is_connected("area_exited", exited_cb)) {
            interact_area->connect("area_exited", exited_cb);
        }
    } else {
        UtilityFunctions::push_warning("Player: no se encontro el nodo InteractArea");
    }

    
    // --- AudioStreamPlayer2D references for sound effects ---
    slash_sfx = get_node<AudioStreamPlayer2D>(NodePath("slash sfx"));
    jump_sfx = get_node<AudioStreamPlayer2D>(NodePath("jump sfx"));
    kunai_sfx = get_node<AudioStreamPlayer2D>(NodePath("kunai sfx"));
    hurt_sfx = get_node<AudioStreamPlayer2D>(NodePath("hurt sfx"));


    Player::AjustarCamara();
    /*
    // Busca un nodo hijo llamado "AnimatedSprite2D" (cambia el nombre si el tuyo se llama distinto)
    animated_sprite = get_node<AnimatedSprite2D>("AnimatedSprite2D");
    if (animated_sprite) {
        //UtilityFunctions::print("¡EXITO: Nodo AnimatedSprite2D encontrado!");

        // 2. Comprobar si tiene asignado el recurso de SpriteFrames
        Ref<SpriteFrames> frames = animated_sprite->get_sprite_frames();
        if (frames.is_valid()) {
            ////UtilityFunctions::print("¡EXITO: El recurso SpriteFrames esta cargado!");

            // 3. Comprobar si existen las animaciones que intentas reproducir
            if (frames->has_animation("Idle")) {
                ////UtilityFunctions::print("-> Animacion 'Idle' encontrada.");
            } else {
                ////UtilityFunctions::print("-> ADVERTENCIA: La animacion 'Idle' NO existe en el SpriteFrames.");
            }

            if (frames->has_animation("jump")) {
                ////UtilityFunctions::print("-> Animacion 'jump' encontrada.");
            } else {
                ////UtilityFunctions::print("-> ADVERTENCIA: La animacion 'jump' NO existe en el SpriteFrames.");
            }
        } else {
            ////UtilityFunctions::print("-> ERROR: El AnimatedSprite2D no tiene un SpriteFrames asignado en el inspector de Godot.");
        }
    } else {
        ////UtilityFunctions::print("-> ERROR: No se encontro el nodo AnimatedSprite2D en la escena.");
    }*/
}
void Player:: damage_player(int damage, Node2D *source) {
    if (is_dead || damage <= 0 || invincibility_remaining > 0.0) {
        return;
    }

    health -= damage;
    if (health <= 0) {
        health = 0;
        is_dead = true;
        set_velocity(Vector2(0, 0));
        actualizar_barra_vida();
        Game_Over();
        return;
    }
    atackar = false;
    area_collision->set_deferred("disabled", true);
  //  HitPlayer(source);
    actualizar_barra_vida();
    ////UtilityFunctions::print("Vida del jugador: ", health);
}
void Player::_on_hurtbox_area_entered(Area2D *area) {
    if (area == nullptr) {
        return;
    }
      ////UtilityFunctions::print("entro", health);
    Node *parent = area->get_parent();
    if (parent != nullptr && parent->is_in_group("enemy")) {
         //UtilityFunctions::print("es enemigo", health);
        //UtilityFunctions::print("Nombre del padre: ", parent->get_name());
        Variant dmg_var = parent->get("damage");
        int dmg = (dmg_var.get_type() != Variant::NIL) ? int(dmg_var) : 10;
       Node2D *source_2d = Object::cast_to<Node2D>(parent);
       damage_player(dmg, source_2d);
    }
}
void Player::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (is_dead) {
        return;
    }

    if (invincibility_remaining > 0.0) {
        invincibility_remaining = std::max(0.0, invincibility_remaining - delta);
    }

    if (speed_boost_remaining > 0.0) {
        speed_boost_remaining -= delta;
        if (speed_boost_remaining <= 0.0) {
            speed_boost_remaining = 0.0;
            speed_multiplier = 1.0;
        }
    }

    Input *input = Input::get_singleton();
    Vector2 velocity = get_velocity();

    // Gravedad
    if (!is_on_floor()) {
        velocity += get_gravity() * delta;
    }
    if (hitPlayer) {
    // Mantiene el empuje horizontal del golpe y solo aplica gravedad/salto vertical
    set_velocity(velocity);
    move_and_slide();
    return;
    }
    if (lanzando_kunai) {
        tiempo_lanzamiento += delta;
        if (!kunai_lanzado && tiempo_lanzamiento >= 0.25) {
            lanzar_proyectil();
            kunai_lanzado = true;
        }

        velocity.x = 0.0;
        set_velocity(velocity);
        move_and_slide();
        return;
    }
   if (!atackar) {
       if (input->is_action_just_pressed("lanzar_kunai")) {
           lanzando_kunai = true;
           kunai_lanzado = false;
           tiempo_lanzamiento = 0.0;
           velocity.x = 0.0;
           if (anim_sprite != nullptr) {
               anim_sprite->play("throw");
               //UtilityFunctions::print("Animacion throw iniciada");
           }
           set_velocity(velocity);
           move_and_slide();
           return;
       }

        // Salto
        if (input->is_action_just_pressed("ui_accept") && is_on_floor()) {
            velocity.y = jump_velocity;
        }

        // Movimiento horizontal
      double direction = input->get_axis("ui_left", "ui_right");
    if (direction != 0.0) {
    velocity.x = direction * speed * speed_multiplier;

    bool mirando_izquierda = (direction < 0.0);
    if (anim_sprite != nullptr) {
        anim_sprite->set_flip_h(mirando_izquierda);
    }

    /* if (collision_shape != nullptr) {
        Vector2 p = collision_shape->get_position();
        p.x = mirando_izquierda ? -21.54 : 20;
        collision_shape->set_position(p);
    }*/
   

    if (area_2d != nullptr) {
        Vector2 p = area_2d->get_position();
        p.x = mirando_izquierda ? -40.56 : 0.0;
        area_2d->set_position(p);
    }
} else {
    velocity.x = 0.0;
}

        // Iniciar ataque
     if (input->is_action_just_pressed("atack") && !hitPlayer) {
    atackar = true;
    if (area_collision != nullptr) {
        area_collision->set_deferred("disabled", false);
    }
    velocity.x = 0.0;
    if (anim_sprite != nullptr) {
        anim_sprite->play("Atack");
    }
  if (area_2d != nullptr) {
    TypedArray<Node2D> overlapping = area_2d->get_overlapping_bodies();
    for (int i = 0; i < overlapping.size(); i++) {
        Node *body = Object::cast_to<Node>(overlapping[i]);
        if (body != nullptr) {
            evaluar_cuerpo_golpe(body);
        }
    }
}
}
    } else {
        velocity.x = 0.0;
    }
    if(input->is_action_just_pressed("interact")) {
        if (current_interactable != nullptr && current_interactable->has_method("interact")) {
            current_interactable->call("interact");
        }else {
            UtilityFunctions::print("No hay objeto interactuable cerca.", current_interactable);
        }
    }

    set_velocity(velocity);
    move_and_slide();
   
    /*
if (animated_sprite) {
        if (!is_on_floor() && get_velocity().y < 0) {
            animated_sprite->play("jump"); // Reproduce la animación de salto
        } 
        else if (direction != 0) {
            animated_sprite->play("walk"); // Reproduce la animación de caminar
            animated_sprite->set_flip_h(direction < 0); // Voltea el sprite según la dirección
        } 
        else {
            animated_sprite->play("Idle"); // Reproduce la animación por defecto
        }
    }*/

    if (anim_sprite != nullptr && !hitPlayer && !atackar) {
        StringName current_anim = anim_sprite->get_animation();
        bool esta_en_anim_puntual = (current_anim == StringName("Atack") || current_anim == StringName("Hit"));

        if (!esta_en_anim_puntual) {
           if (!is_on_floor()) {
                // Prioridad en el aire: salto (cambia "jump" por el nombre exacto en tu SpriteFrames)
                if (current_anim != StringName("jump")) {
                    anim_sprite->play("jump");
                }
            } else if (std::abs(velocity.x) > 1.0) {
                if (current_anim != StringName("walk")) {
                    anim_sprite->play("walk");
                }
            } else {
                if (current_anim != StringName("Idle")) {
                    anim_sprite->play("Idle");
                }
            }
        }
    }
}

void Player::set_proyectil_scene_path(const NodePath &p_path) {
    proyectil_scene_path = p_path;
    if (Engine::get_singleton() != nullptr && !Engine::get_singleton()->is_editor_hint() &&
        !proyectil_scene_path.is_empty()) {
        proyectil_scene = ResourceLoader::get_singleton()->load(String(proyectil_scene_path));
    }
}

NodePath Player::get_proyectil_scene_path() const {
    return proyectil_scene_path;
}

void Player::lanzar_proyectil() {
    if (!proyectil_scene.is_valid()) {
        UtilityFunctions::push_error("Player: la escena del proyectil no esta cargada");
        return;
    }

    Node *instancia = proyectil_scene->instantiate();
    Node2D *proyectil = Object::cast_to<Node2D>(instancia);
    if (proyectil == nullptr) {
        UtilityFunctions::push_error("Player: la escena del proyectil debe tener un nodo raiz Node2D");
        return;
    }

    const double direccion_x = anim_sprite != nullptr && anim_sprite->is_flipped_h() ? -1.0 : 1.0;
    const Vector2 direccion(direccion_x, 0.0);
    proyectil->set("direccion", direccion);
    proyectil->set("es_del_jugador", true);

    Vector2 scale = proyectil->get_scale();
    scale.x = std::abs(scale.x) * (direccion_x < 0.0 ? -1.0 : 1.0);
    proyectil->set_scale(scale);

    Node *parent = get_parent();
    if (parent != nullptr) {
        parent->add_child(proyectil);
    } else {
        add_child(proyectil);
    }

    proyectil->set_global_position(get_global_position() + Vector2(direccion_x * 30.0, -5.0));
}

void Player::AjustarCamara()
{
    Camera2D *cam = get_node<Camera2D>(NodePath("Camera2D"));
    if (cam != nullptr && get_tree() != nullptr && get_tree()->get_current_scene() != nullptr) {
        TileMapLayer *tilemap = Object::cast_to<TileMapLayer>(
            get_tree()->get_current_scene()->find_child("TileMapLayer", true, false)
        );
        UtilityFunctions::print("se llego hasta aca");

        if (tilemap != nullptr && tilemap->get_tile_set().is_valid()) {
            Rect2i used_rect = tilemap->get_used_rect();
            Vector2i tile_size = tilemap->get_tile_set()->get_tile_size();

            Vector2 local_top_left = Vector2(used_rect.position * tile_size);
            Vector2 local_bottom_right = Vector2((used_rect.position + used_rect.size) * tile_size);

            Vector2 global_top_left = tilemap->to_global(local_top_left);
            Vector2 global_bottom_right = tilemap->to_global(local_bottom_right);

            cam->set_limit(SIDE_LEFT, static_cast<int32_t>(global_top_left.x));
            cam->set_limit(SIDE_TOP, static_cast<int32_t>(global_top_left.y));
            cam->set_limit(SIDE_RIGHT, static_cast<int32_t>(global_bottom_right.x));
            cam->set_limit(SIDE_BOTTOM, static_cast<int32_t>(global_bottom_right.y));
         //   cam->set_zoom(Vector2(3.5f, 3.5f));
        }
    }


}
bool Player::_on_animation_finished() {
   
    if (anim_sprite != nullptr && anim_sprite->get_animation() == StringName("throw")) {
        lanzando_kunai = false;
        kunai_lanzado = false;
        tiempo_lanzamiento = 0.0;
        anim_sprite->play("Idle");
        return true;
    }
    if (anim_sprite != nullptr && (anim_sprite->get_animation() == StringName("Atack"))) {
         anim_sprite->play("Idle");
         area_collision->set_deferred("disabled", true);
         atackar = false;
        return true;
    }
    if(anim_sprite !=nullptr && (anim_sprite->get_animation() == StringName("Hit"))){
        anim_sprite->play("Idle");
        hitPlayer = false;
        velocity = Vector2(0, 0);
        return true;
    }
    return false;
}
void Player::HitPlayer(Node2D *source) {
    if (health <= 0) {
        anim_sprite->play("Dead");
        return;
    }
    hitPlayer = true;

    double knockback_x = 50.0; // Ajusta la fuerza horizontal según se sienta mejor
    double knockback_y = -200.0;
    double dir_x = 0.0;

    if (source != nullptr) {
        Variant dir_var = source->get("direccion");
        if (dir_var.get_type() == Variant::VECTOR2) {
            Vector2 d = dir_var;
            if (std::abs(d.x) > 0.001) {
                dir_x = (d.x > 0.0) ? 1.0 : -1.0;
            }
        }

        // 2. Respaldo por velocidad si el nodo origen usa "velocity"
        if (dir_x == 0.0) {
            Variant vel_var = source->get("velocity");
            if (vel_var.get_type() == Variant::VECTOR2) {
                Vector2 v = vel_var;
                if (std::abs(v.x) > 1.0) {
                    dir_x = (v.x > 0.0) ? 1.0 : -1.0;
                }
            }
        }

        // 3. Respaldo por posición relativa: empuja alejándose del origen del golpe
        if (dir_x == 0.0) {
            double diff_x = get_global_position().x - source->get_global_position().x;
            if (std::abs(diff_x) > 0.5) {
                dir_x = (diff_x > 0.0) ? 1.0 : -1.0;
            }
        }
    }

    // 4. Último respaldo si no hay source o ambos están en el mismo X
    if (dir_x == 0.0 && anim_sprite != nullptr) {
        if (source == nullptr) {
            //UtilityFunctions::print("no colo: ", health);
        }
        dir_x = anim_sprite->is_flipped_h() ? 1.0 : -1.0;
    }

    set_velocity(Vector2(dir_x * knockback_x, knockback_y));

    if (anim_sprite != nullptr) {
        anim_sprite->play("Hit");
    }
}
void Player::HitLava(double impulso_y) {
    if (health <= 0) {
        return;
    }

    hitPlayer = true;

    Vector2 vel_actual = get_velocity();
    set_velocity(Vector2(vel_actual.x, impulso_y));

    if (anim_sprite != nullptr) {
        anim_sprite->play("Hit");
    }
}
// En Player.cpp
void Player::_on_area_2d_body_entered(Node *body) {
    evaluar_cuerpo_golpe(body);
}

void Player::evaluar_cuerpo_golpe(Node *body) {
 if (body == nullptr) {
        return;
    }

    //UtilityFunctions::print("Player Area2D toco a: ", body->get_name(), " | en grupo enemy: ", body->is_in_group("enemy"));

    if (body->is_in_group("enemy")|| body->is_in_group("bandido")) {
        if (body->has_method("damage_enemy")) {
            body->call("damage_enemy", 20, this);
        } else {
            //UtilityFunctions::print("AVISO: el enemigo no tiene el metodo damage_enemy enlazado");
        }
    }
}
void Player::add_score(int amount) {
   // score += amount;
    Node *n = (get_tree() != nullptr) ? get_tree()->get_current_scene() : nullptr;;
    SetDePrueba *state = Object::cast_to<SetDePrueba>(n);
    if (state != nullptr) {
        state->add_score(amount);
    }else {
        //UtilityFunctions::print("Player: no se encontro el nodo SetDePrueba en la escena actual");
    }
}
void Player::Game_Over() {
    // Deshabilita el área de colisión para que no pueda recibir más daño
    if (area_collision != nullptr) {
        area_collision->set_deferred("disabled", true);
    }
    is_dead = true;
    set_velocity(Vector2(0, 0));
    if (anim_sprite != nullptr) {
        anim_sprite->play("Dead");
    }
    
    // Cambia la escena a la pantalla de Game Over
    // En Player.cpp justo antes de ir a game_over:
   //int current_score = score;

if (get_tree() != nullptr && get_tree()->get_current_scene() != nullptr) {

    SceneTree *tree = get_tree();
    int final_score = score;
    Node *current_scene = tree->get_current_scene();

// 1. Obtener el score desde SetDePrueba mientras aún existe
    if (current_scene != nullptr) {
        SetDePrueba *nivel = Object::cast_to<SetDePrueba>(current_scene);
        if (nivel == nullptr) {
            nivel = Object::cast_to<SetDePrueba>(current_scene->find_child("SetDePrueba", true, false));
        }
        if (nivel != nullptr && nivel->has_method("get_score")) {
            final_score = int(nivel->call("get_score"));
        }
    }

    Node *transition = get_node_or_null("/root/SceneTransitionGlobal");
    if (transition != nullptr) {
        transition->set("pending_score", final_score);
        transition->call("fade_to_scene", "res://Scenes/Game/game_over.tscn", 1.33, 0.25);
        return;
    }else {
        UtilityFunctions::push_error("Player: no se encontro el nodo SceneTransition en la escena actual");
    }
    }
}
// Ejemplo en Player.cpp usando un Area2D llamado "InteractArea"
void Player::_on_interact_area_entered(Area2D *p_area) {
    if (p_area != nullptr) {
      //  UtilityFunctions::print("Entro area: ", p_area->get_name(), " padre: ", p_area->get_parent()->get_name());
        current_interactable = p_area->get_parent();
    }
}

void Player::_on_interact_area_exited(Area2D *p_area) {
    if (p_area != nullptr && current_interactable == p_area->get_parent()) {
        current_interactable = nullptr;
    }
}

void Player::_unhandled_input(const Ref<InputEvent> &p_event) {
    /*
    if (p_event.is_valid() && p_event->is_action_pressed("interact")) {
        if (current_interactable != nullptr && current_interactable->has_method("interact")) {
            current_interactable->call("interact");
        }
    }*/
}

