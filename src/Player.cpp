// Player.cpp
#include "Player.h"
#include "kunai.hpp"
#include "SetDePrueba.h"

#include <cmath>
#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/tile_map_layer.hpp>
#include <godot_cpp/classes/tile_set.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void Player::_bind_methods() {
    // --- Ninja movement & state bindings ---
    BIND_ENUM_CONSTANT(MOVE);
    BIND_ENUM_CONSTANT(CLIMB);

    ClassDB::bind_method(D_METHOD("set_state", "p_state"), &Player::set_state);
    ClassDB::bind_method(D_METHOD("get_state"), &Player::get_state);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "state", PROPERTY_HINT_ENUM, "MOVE,CLIMB"), "set_state", "get_state");

    ClassDB::bind_method(D_METHOD("set_max_speed", "p_val"), &Player::set_max_speed);
    ClassDB::bind_method(D_METHOD("get_max_speed"), &Player::get_max_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_speed"), "set_max_speed", "get_max_speed");

    ClassDB::bind_method(D_METHOD("set_acceleration", "p_val"), &Player::set_acceleration);
    ClassDB::bind_method(D_METHOD("get_acceleration"), &Player::get_acceleration);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "acceleration"), "set_acceleration", "get_acceleration");

    ClassDB::bind_method(D_METHOD("set_air_acceleration", "p_val"), &Player::set_air_acceleration);
    ClassDB::bind_method(D_METHOD("get_air_acceleration"), &Player::get_air_acceleration);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "air_acceleration"), "set_air_acceleration", "get_air_acceleration");

    ClassDB::bind_method(D_METHOD("set_friction", "p_val"), &Player::set_friction);
    ClassDB::bind_method(D_METHOD("get_friction"), &Player::get_friction);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "friction"), "set_friction", "get_friction");

    ClassDB::bind_method(D_METHOD("set_air_friction", "p_val"), &Player::set_air_friction);
    ClassDB::bind_method(D_METHOD("get_air_friction"), &Player::get_air_friction);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "air_friction"), "set_air_friction", "get_air_friction");

    ClassDB::bind_method(D_METHOD("set_up_gravity", "p_val"), &Player::set_up_gravity);
    ClassDB::bind_method(D_METHOD("get_up_gravity"), &Player::get_up_gravity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "up_gravity"), "set_up_gravity", "get_up_gravity");

    ClassDB::bind_method(D_METHOD("set_down_gravity", "p_val"), &Player::set_down_gravity);
    ClassDB::bind_method(D_METHOD("get_down_gravity"), &Player::get_down_gravity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "down_gravity"), "set_down_gravity", "get_down_gravity");

    ClassDB::bind_method(D_METHOD("set_jump_amount", "p_val"), &Player::set_jump_amount);
    ClassDB::bind_method(D_METHOD("get_jump_amount"), &Player::get_jump_amount);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "jump_amount"), "set_jump_amount", "get_jump_amount");

    // --- Existing Player bindings ---
    ClassDB::bind_method(D_METHOD("damage_player", "damage", "source"), &Player::damage_player, DEFVAL(nullptr));
    ClassDB::bind_method(D_METHOD("_on_hurtbox_area_entered", "area"), &Player::_on_hurtbox_area_entered);
    ClassDB::bind_method(D_METHOD("_on_area_2d_body_entered", "body"), &Player::_on_area_2d_body_entered);
    ClassDB::bind_method(D_METHOD("_on_interact_area_entered", "area"), &Player::_on_interact_area_entered);
    ClassDB::bind_method(D_METHOD("_on_interact_area_exited", "area"), &Player::_on_interact_area_exited);

    ClassDB::bind_method(D_METHOD("set_health", "p_health"), &Player::set_health);
    ClassDB::bind_method(D_METHOD("get_health"), &Player::get_health);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "health"), "set_health", "get_health");

    ClassDB::bind_method(D_METHOD("set_health_bar_path", "p_path"), &Player::set_health_bar_path);
    ClassDB::bind_method(D_METHOD("get_health_bar_path"), &Player::get_health_bar_path);
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "health_bar_path"), "set_health_bar_path", "get_health_bar_path");

    ClassDB::bind_method(D_METHOD("set_proyectil_scene_path", "p_path"), &Player::set_proyectil_scene_path);
    ClassDB::bind_method(D_METHOD("get_proyectil_scene_path"), &Player::get_proyectil_scene_path);
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "proyectil_scene_path"), "set_proyectil_scene_path", "get_proyectil_scene_path");

    ClassDB::bind_method(D_METHOD("HitPlayer", "source"), &Player::HitPlayer, DEFVAL(nullptr));
    ClassDB::bind_method(D_METHOD("HitLava", "impulso_y"), &Player::HitLava, DEFVAL(-300.0));
    ClassDB::bind_method(D_METHOD("add_score", "amount"), &Player::add_score);
    ClassDB::bind_method(D_METHOD("get_score"), &Player::get_score);

    ClassDB::bind_method(D_METHOD("set_attack_damage", "p_damage"), &Player::set_attack_damage);
    ClassDB::bind_method(D_METHOD("get_attack_damage"), &Player::get_attack_damage);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "attack_damage"), "set_attack_damage", "get_attack_damage");
}

void Player::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    // --- Ninja scene nodes & kunai ---
    if (!proyectil_scene_path.is_empty()) {
        kunai_scene = ResourceLoader::get_singleton()->load(String(proyectil_scene_path));
    }

    animation_player_upper = get_node<AnimationPlayer>(NodePath("AnimationPlayer upper"));
    animation_player_lower = get_node<AnimationPlayer>(NodePath("AnimationPlayer lower"));
    anchor = get_node<Node2D>(NodePath("anchor"));
    ray_cast_upper = get_node<RayCast2D>(NodePath("anchor/RayCastUpper"));
    ray_cast_lower = get_node<RayCast2D>(NodePath("anchor/RayCastLower"));

    if (animation_player_lower != nullptr && animation_player_upper != nullptr) {
        animation_player_lower->connect("current_animation_changed", callable_mp(this, &Player::_on_lower_animation_changed));
        animation_player_upper->connect("animation_finished", callable_mp(this, &Player::_on_upper_animation_finished));
    }

    // --- Player combat, hurtbox, interaction & camera setup ---
    area_2d = get_node<Area2D>(NodePath("Area2D"));
    if (area_2d == nullptr && anchor != nullptr) {
        area_2d = anchor->get_node<Area2D>(NodePath("Area2D"));
    }

    if (area_2d != nullptr) {
        attack_area_base_x = std::abs(area_2d->get_position().x);
        area_collision = area_2d->get_node<CollisionShape2D>(NodePath("CollisionShape2D"));
        if (area_collision != nullptr) {
            area_collision->set_disabled(true);
        }
        Callable cb(this, "_on_area_2d_body_entered");
        if (!area_2d->is_connected("body_entered", cb)) {
            area_2d->connect("body_entered", cb);
        }
    }

    actualizar_barra_vida();

    hurtbox = get_node<Area2D>(NodePath("anchor/Hurtbox"));
    if (hurtbox != nullptr) {
        Callable cb(this, "_on_hurtbox_area_entered");
        if (!hurtbox->is_connected("area_entered", cb)) {
            hurtbox->connect("area_entered", cb);
        }
    }

    interact_area = get_node<Area2D>(NodePath("anchor/InteractArea"));
    if (interact_area != nullptr) {
        Callable entered_cb(this, "_on_interact_area_entered");
        if (!interact_area->is_connected("area_entered", entered_cb)) {
            interact_area->connect("area_entered", entered_cb);
        }
        Callable exited_cb(this, "_on_interact_area_exited");
        if (!interact_area->is_connected("area_exited", exited_cb)) {
            interact_area->connect("area_exited", exited_cb);
        }
    }

    // --- AudioStreamPlayer2D references for sound effects ---
    slash_sfx = get_node<AudioStreamPlayer2D>(NodePath("slash sfx"));
    jump_sfx = get_node<AudioStreamPlayer2D>(NodePath("jump sfx"));
    kunai_sfx = get_node<AudioStreamPlayer2D>(NodePath("kunai sfx"));
    hurt_sfx = get_node<AudioStreamPlayer2D>(NodePath("hurt sfx"));

    AjustarCamara();
}

void Player::_on_lower_animation_changed(const String &animation_name) {
    if (animation_player_upper == nullptr) {
        return;
    }
    String current = animation_player_upper->get_current_animation();
    if (current == "attack" || current == "throw" || current == "Hit" || current == "Dead") {
        return;
    }
    if (animation_player_upper->has_animation(animation_name)) {
        animation_player_upper->play(animation_name);
    }
}

void Player::_on_upper_animation_finished(const String &animation_name) {
    if (animation_name == "attack") {
        atackar = false;
        if (area_collision != nullptr) {
            area_collision->set_deferred("disabled", true);
        }
    } else if (animation_name == "Hit") {
        hitPlayer = false;
        set_velocity(Vector2(0, 0));
    } else if (animation_name != "throw") {
        return;
    }

    if (animation_player_upper != nullptr && animation_player_lower != nullptr) {
        String lower_anim = animation_player_lower->get_current_animation();
        if (animation_player_upper->has_animation(lower_anim)) {
            animation_player_upper->play(lower_anim);
            animation_player_upper->seek(animation_player_lower->get_current_animation_position());
        }
    }
}

void Player::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (is_dead) {
        return;
    }

    Input *input = Input::get_singleton();

    if (input->is_action_just_pressed("interact")) {
        if (current_interactable != nullptr && current_interactable->has_method("interact")) {
            current_interactable->call("interact");
        } else {
            UtilityFunctions::print("No hay objeto interactuable cerca.", current_interactable);
        }
    }

    if (hitPlayer) {
        apply_gravity(delta);
        move_and_slide();
        if (is_on_floor() && get_velocity().y >= 0.0) {
            hitPlayer = false;
        }
        return;
    }

    Vector2 vel = get_velocity();

    switch (state) {
        case MOVE: {
            coyote_time -= delta;

            double x_input = input->get_axis("move_left", "move_right");

            apply_gravity(delta);
            vel = get_velocity();

            if (input->is_action_just_pressed("jump") && (is_on_floor() || coyote_time > 0.0)) {
                jump();
                vel = get_velocity();
            }

            if (input->is_action_just_pressed("attack")) {
                atackar = true;
                if (area_collision != nullptr) {
                    area_collision->set_deferred("disabled", false);
                }
                if (animation_player_upper != nullptr) {
                    animation_player_upper->play("attack");
                }
                if (slash_sfx != nullptr) {
                    slash_sfx->play();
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

            if (input->is_action_just_pressed("throw")) {
                if (animation_player_upper != nullptr) {
                    animation_player_upper->play("throw");
                }
                lanzar_proyectil();
            }

            if (x_input == 0.0) {
                apply_friction(delta);
                if (animation_player_lower != nullptr) {
                    animation_player_lower->play("stand");
                }
            } else {
                accelerate_horizontal(x_input, delta);
                if (anchor != nullptr) {
                    Vector2 s = anchor->get_scale();
                    s.x = -Math::sign(x_input) * std::abs(s.y);
                    s.y = std::abs(s.y);
                    anchor->set_scale(s);

                    if (area_2d != nullptr && area_2d->get_parent() == this && attack_area_base_x > 0.0) {
                        Vector2 p = area_2d->get_position();
                        p.x = (x_input < 0.0) ? -attack_area_base_x : attack_area_base_x;
                        area_2d->set_position(p);
                    }
                }
                if (animation_player_lower != nullptr) {
                    animation_player_lower->play("run");
                }
            }

            if (!is_on_floor() && animation_player_lower != nullptr) {
                animation_player_lower->play("jump");
            }

            bool was_on_floor = is_on_floor();
            move_and_slide();
            vel = get_velocity();

            if (was_on_floor && !is_on_floor() && vel.y >= 0.0) {
                coyote_time = 0.05;
            }

            if (should_climb()) {
                if (animation_player_upper != nullptr) {
                    animation_player_upper->play("hang");
                }
                state = CLIMB;
            }
            break;
        }

        case CLIMB: {
            Vector2 wall_normal = get_wall_normal();

            double y_axis = input->get_axis("move_up", "move_down");
            double x_axis = input->get_axis("move_left", "move_right");

            vel.x = 0.0;
            vel.y = y_axis * max_speed * 0.8;
            set_velocity(vel);

            move_and_slide();

            if (animation_player_lower != nullptr) {
                if (y_axis != 0.0) {
                    animation_player_lower->play("climb");
                } else {
                    animation_player_lower->play("hang");
                }
            }

            bool request_detach = (Math::sign(x_axis) == wall_normal.x);
            bool request_wall_jump = (
                (request_detach || input->is_action_just_pressed("jump"))
                && !input->is_action_pressed("move_down")
            );

            if (request_wall_jump) {
                vel = get_velocity();
                vel.x = wall_normal.x * max_speed;
                set_velocity(vel);

                if (anchor != nullptr) {
                    Vector2 s = anchor->get_scale();
                    s.x = -Math::sign(vel.x) * std::abs(s.y);
                    s.y = std::abs(s.y);
                    anchor->set_scale(s);
                }

                jump();
                state = MOVE;
            }

            if (!should_climb() || request_detach) {
                if (input->is_action_pressed("move_up")) {
                    jump();
                }
                state = MOVE;
            }
            break;
        }
    }
}

void Player::set_proyectil_scene_path(const NodePath &p_path) {
    proyectil_scene_path = p_path;
    if (Engine::get_singleton() != nullptr && !Engine::get_singleton()->is_editor_hint() &&
        !proyectil_scene_path.is_empty()) {
        kunai_scene = ResourceLoader::get_singleton()->load(String(proyectil_scene_path));
    }
}

NodePath Player::get_proyectil_scene_path() const {
    return proyectil_scene_path;
}

void Player::lanzar_proyectil() {
    UtilityFunctions::print("lanzar_proyectil() -> path: ", proyectil_scene_path, " valid: ", kunai_scene.is_valid());
    if (!kunai_scene.is_valid() || anchor == nullptr) {
        return;
    }

    if (kunai_sfx != nullptr) {
        kunai_sfx->play();
    }

    Node *instance = kunai_scene->instantiate();
    Kunai *k = Object::cast_to<Kunai>(instance);
    if (k != nullptr) {
        k->set_global_position(anchor->get_global_position());
        double dir = (anchor->get_global_transform().columns[0].x < 0.0) ? 1.0 : -1.0;
        //k->set_vel(-anchor->get_scale().x);
        k->set_vel(dir);
        if (get_parent() != nullptr) {
            get_parent()->add_child(k);
        } else {
            add_child(k);
        }
    }
}

// --- Physics helpers ---

void Player::jump() {
    Vector2 vel = get_velocity();
    vel.y = -jump_amount;
    set_velocity(vel);
    if (jump_sfx != nullptr) 
    {
        jump_sfx->play();
    }
}

void Player::accelerate_horizontal(double horizontal_direction, double delta) {
    double accel_amount = is_on_floor() ? acceleration : air_acceleration;
    Vector2 vel = get_velocity();
    vel.x = Math::move_toward(static_cast<double>(vel.x), max_speed * horizontal_direction, accel_amount * delta);
    set_velocity(vel);
}

void Player::apply_friction(double delta) {
    double fric_amount = is_on_floor() ? friction : air_friction;
    Vector2 vel = get_velocity();
    vel.x = Math::move_toward(static_cast<double>(vel.x), 0.0, fric_amount * delta);
    set_velocity(vel);
}

void Player::apply_gravity(double delta) {
    if (!is_on_floor()) {
        Vector2 vel = get_velocity();
        if (vel.y <= 0.0) {
            vel.y += up_gravity * delta;
        } else {
            vel.y += down_gravity * delta;
        }
        set_velocity(vel);
    }
}

bool Player::should_climb() const {
    if (ray_cast_upper == nullptr || ray_cast_lower == nullptr) {
        return false;
    }
    return ray_cast_upper->is_colliding()
        && ray_cast_lower->is_colliding()
        && !is_on_floor();
}

// --- Health, Combat, UI & World Logic ---

void Player::set_health(int p_health) {
    health = p_health;
    if (health < 0) {
        health = 0;
    }
    actualizar_barra_vida();
}

int Player::get_health() const {
    return health;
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

void Player::damage_player(int damage, Node2D *source) {
    if (is_dead) {
        return;
    }

    health -= damage;

    if (hurt_sfx != nullptr) {
        hurt_sfx->play();
    }
    
    if (health <= 0) {
        health = 0;
        is_dead = true;
        set_velocity(Vector2(0, 0));
        actualizar_barra_vida();
        Game_Over();
        return;
    }

    atackar = false;
    if (area_collision != nullptr) {
        area_collision->set_deferred("disabled", true);
    }
    actualizar_barra_vida();
}

void Player::_on_hurtbox_area_entered(Area2D *area) {
    if (area == nullptr) {
        return;
    }

    Node *parent = area->get_parent();
    if (parent != nullptr && parent->is_in_group("enemy")) {
        Variant dmg_var = parent->get("damage");
        int dmg = (dmg_var.get_type() != Variant::NIL) ? int(dmg_var) : 10;
        Node2D *source_2d = Object::cast_to<Node2D>(parent);
        damage_player(dmg, source_2d);
    }
}

void Player::HitPlayer(Node2D *source) {
    if (health <= 0) {
        if (animation_player_upper != nullptr && animation_player_upper->has_animation("Dead")) {
            animation_player_upper->play("Dead");
        }
        return;
    }

    hitPlayer = true;
    state = MOVE;

    double knockback_x = 50.0;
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

        if (dir_x == 0.0) {
            Variant vel_var = source->get("velocity");
            if (vel_var.get_type() == Variant::VECTOR2) {
                Vector2 v = vel_var;
                if (std::abs(v.x) > 1.0) {
                    dir_x = (v.x > 0.0) ? 1.0 : -1.0;
                }
            }
        }

        if (dir_x == 0.0) {
            double diff_x = get_global_position().x - source->get_global_position().x;
            if (std::abs(diff_x) > 0.5) {
                dir_x = (diff_x > 0.0) ? 1.0 : -1.0;
            }
        }
    }

    if (dir_x == 0.0 && anchor != nullptr) {
        //dir_x = (anchor->get_scale().x < 0.0) ? 1.0 : -1.0;
        dir_x = (anchor->get_global_transform().columns[0].x < 0.0) ? 1.0 : -1.0;
    }

    set_velocity(Vector2(dir_x * knockback_x, knockback_y));

    if (animation_player_upper != nullptr && animation_player_upper->has_animation("Hit")) {
        animation_player_upper->play("Hit");
    }
}

void Player::HitLava(double impulso_y) {
    if (health <= 0) {
        return;
    }

    hitPlayer = true;
    state = MOVE;

    Vector2 vel_actual = get_velocity();
    set_velocity(Vector2(vel_actual.x, impulso_y));

    if (animation_player_upper != nullptr && animation_player_upper->has_animation("Hit")) {
        animation_player_upper->play("Hit");
    }
}

void Player::_on_area_2d_body_entered(Node *body) {
    evaluar_cuerpo_golpe(body);
}

void Player::evaluar_cuerpo_golpe(Node *body) {
    if (body == nullptr) {
        return;
    }

    if (body->is_in_group("enemy") || body->is_in_group("bandido")) {
        if (body->has_method("damage_enemy")) {
            body->call("damage_enemy", attack_damage, this);
        }
    }
}

void Player::add_score(int amount) {
    Node *n = (get_tree() != nullptr) ? get_tree()->get_current_scene() : nullptr;
    SetDePrueba *state_node = Object::cast_to<SetDePrueba>(n);
    if (state_node != nullptr) {
        state_node->add_score(amount);
    }
}

void Player::AjustarCamara() {
    Camera2D *cam = get_node<Camera2D>(NodePath("Camera2D"));
    if (cam != nullptr && get_tree() != nullptr && get_tree()->get_current_scene() != nullptr) {
        TileMapLayer *tilemap = Object::cast_to<TileMapLayer>(
            get_tree()->get_current_scene()->find_child("TileMapLayer", true, false)
        );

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
        }
    }
}

void Player::Game_Over() {
    if (area_collision != nullptr) {
        area_collision->set_deferred("disabled", true);
    }
    is_dead = true;
    set_velocity(Vector2(0, 0));

    if (animation_player_upper != nullptr && animation_player_upper->has_animation("Dead")) {
        animation_player_upper->play("Dead");
    }

    if (get_tree() != nullptr && get_tree()->get_current_scene() != nullptr) {
        SceneTree *tree = get_tree();
        int final_score = score;
        Node *current_scene = tree->get_current_scene();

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
            transition->call("fade_to_scene", "res://Scenes/game_over.tscn", 1.33, 0.25);
        } else {
            UtilityFunctions::push_error("Player: no se encontro el nodo SceneTransitionGlobal en la escena actual");
        }
    }
}

void Player::_on_interact_area_entered(Area2D *p_area) {
    if (p_area != nullptr) {
        UtilityFunctions::print("Entro area: ", p_area->get_name(), " padre: ", p_area->get_parent()->get_name());
        current_interactable = p_area->get_parent();
    }
}

void Player::_on_interact_area_exited(Area2D *p_area) {
    if (p_area != nullptr && current_interactable == p_area->get_parent()) {
        current_interactable = nullptr;
    }
}

// --- Ninja Getters & Setters ---

void Player::set_state(State p_state) { state = p_state; }
Player::State Player::get_state() const { return state; }
void Player::set_max_speed(double p_val) { max_speed = p_val; }
double Player::get_max_speed() const { return max_speed; }
void Player::set_acceleration(double p_val) { acceleration = p_val; }
double Player::get_acceleration() const { return acceleration; }
void Player::set_air_acceleration(double p_val) { air_acceleration = p_val; }
double Player::get_air_acceleration() const { return air_acceleration; }
void Player::set_friction(double p_val) { friction = p_val; }
double Player::get_friction() const { return friction; }
void Player::set_air_friction(double p_val) { air_friction = p_val; }
double Player::get_air_friction() const { return air_friction; }
void Player::set_up_gravity(double p_val) { up_gravity = p_val; }
double Player::get_up_gravity() const { return up_gravity; }
void Player::set_down_gravity(double p_val) { down_gravity = p_val; }
double Player::get_down_gravity() const { return down_gravity; }
void Player::set_jump_amount(double p_val) { jump_amount = p_val; }
double Player::get_jump_amount() const { return jump_amount; }
void Player::set_attack_damage(int p_damage) { attack_damage = p_damage; }
int Player::get_attack_damage() const { return attack_damage; }