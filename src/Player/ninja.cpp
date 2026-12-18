// ninja.cpp
#include "ninja.h"
#include "Player/Kunai.h"
#include "Items/PocionInvencibilidad.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/classes/tile_map_layer.hpp>
#include <godot_cpp/classes/tile_set.hpp>
#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/core/math.hpp>
#include <algorithm>
#include <cmath>

using namespace godot;

void Ninja::_bind_methods() {
    BIND_ENUM_CONSTANT(MOVE);
    BIND_ENUM_CONSTANT(CLIMB);

    ClassDB::bind_method(D_METHOD("set_state", "p_state"), &Ninja::set_state);
    ClassDB::bind_method(D_METHOD("get_state"), &Ninja::get_state);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "state", PROPERTY_HINT_ENUM, "MOVE,CLIMB"), "set_state", "get_state");

    ClassDB::bind_method(D_METHOD("set_max_speed", "p_val"), &Ninja::set_max_speed);
    ClassDB::bind_method(D_METHOD("get_max_speed"), &Ninja::get_max_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_speed"), "set_max_speed", "get_max_speed");

    ClassDB::bind_method(D_METHOD("set_acceleration", "p_val"), &Ninja::set_acceleration);
    ClassDB::bind_method(D_METHOD("get_acceleration"), &Ninja::get_acceleration);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "acceleration"), "set_acceleration", "get_acceleration");

    ClassDB::bind_method(D_METHOD("set_air_acceleration", "p_val"), &Ninja::set_air_acceleration);
    ClassDB::bind_method(D_METHOD("get_air_acceleration"), &Ninja::get_air_acceleration);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "air_acceleration"), "set_air_acceleration", "get_air_acceleration");

    ClassDB::bind_method(D_METHOD("set_friction", "p_val"), &Ninja::set_friction);
    ClassDB::bind_method(D_METHOD("get_friction"), &Ninja::get_friction);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "friction"), "set_friction", "get_friction");

    ClassDB::bind_method(D_METHOD("set_air_friction", "p_val"), &Ninja::set_air_friction);
    ClassDB::bind_method(D_METHOD("get_air_friction"), &Ninja::get_air_friction);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "air_friction"), "set_air_friction", "get_air_friction");

    ClassDB::bind_method(D_METHOD("set_up_gravity", "p_val"), &Ninja::set_up_gravity);
    ClassDB::bind_method(D_METHOD("get_up_gravity"), &Ninja::get_up_gravity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "up_gravity"), "set_up_gravity", "get_up_gravity");

    ClassDB::bind_method(D_METHOD("set_down_gravity", "p_val"), &Ninja::set_down_gravity);
    ClassDB::bind_method(D_METHOD("get_down_gravity"), &Ninja::get_down_gravity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "down_gravity"), "set_down_gravity", "get_down_gravity");

    ClassDB::bind_method(D_METHOD("set_jump_amount", "p_val"), &Ninja::set_jump_amount);
    ClassDB::bind_method(D_METHOD("get_jump_amount"), &Ninja::get_jump_amount);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "jump_amount"), "set_jump_amount", "get_jump_amount");

    ClassDB::bind_method(D_METHOD("set_health", "health"), &Ninja::set_health);
    ClassDB::bind_method(D_METHOD("get_health"), &Ninja::get_health);
    ClassDB::bind_method(D_METHOD("add_kunai_ammo", "amount"), &Ninja::add_kunai_ammo);
    ClassDB::bind_method(D_METHOD("get_kunai_count"), &Ninja::get_kunai_count);
    ClassDB::bind_method(D_METHOD("set_health_bar_path", "path"), &Ninja::set_health_bar_path);
    ClassDB::bind_method(D_METHOD("get_health_bar_path"), &Ninja::get_health_bar_path);
    ClassDB::bind_method(D_METHOD("set_kunai_scene_path"), &Ninja::set_kunai_scene_path);
    ClassDB::bind_method(D_METHOD("get_kunai_scene_path"), &Ninja::get_kunai_scene_path);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "health"), "set_health", "get_health");
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "health_bar_path"), "set_health_bar_path", "get_health_bar_path");
    ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "kunai_scene_path"), "set_kunai_scene_path", "get_kunai_scene_path");
    ClassDB::bind_method(D_METHOD("damage_player", "damage", "source"), &Ninja::damage_player);
    ClassDB::bind_method(D_METHOD("heal", "amount"), &Ninja::heal);
    ClassDB::bind_method(D_METHOD("apply_speed_boost", "bonus", "duration"), &Ninja::apply_speed_boost);
   // ClassDB::bind_method(D_METHOD("hit_player", "source"), &Ninja::hit_player);
    ClassDB::bind_method(D_METHOD("HitPlayer", "source"), &Ninja::HitPlayer);
    ClassDB::bind_method(D_METHOD("HitLava", "impulse_y"), &Ninja::hit_lava);
    ClassDB::bind_method(D_METHOD("add_score", "amount"), &Ninja::add_score);
    ClassDB::bind_method(D_METHOD("get_score"), &Ninja::get_score);
    ClassDB::bind_method(D_METHOD("_on_hurtbox_area_entered", "area"), &Ninja::_on_hurtbox_area_entered);
    ClassDB::bind_method(D_METHOD("_on_attack_body_entered", "body"), &Ninja::_on_attack_body_entered);
    ClassDB::bind_method(D_METHOD("_on_interact_area_entered", "area"), &Ninja::_on_interact_area_entered);
    ClassDB::bind_method(D_METHOD("_on_interact_area_exited", "area"), &Ninja::_on_interact_area_exited);
    ClassDB::bind_method(D_METHOD("_on_item_used", "item"), &Ninja::_on_item_used);
    ClassDB::bind_method(D_METHOD("show_item_pickup", "item", "amount"), &Ninja::show_item_pickup);
    ClassDB::bind_method(D_METHOD("adjust_camera"), &Ninja::adjust_camera);
}

void Ninja::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    set_kunai_scene_path();
    add_to_group("Player");

    animation_player_upper = get_node<AnimationPlayer>("AnimationPlayer upper");
    animation_player_lower = get_node<AnimationPlayer>("AnimationPlayer lower");
    anchor = get_node<Node2D>("anchor");
    sprite_upper = Object::cast_to<Sprite2D>(get_node_or_null("anchor/sprite upper"));
    sprite_lower = Object::cast_to<Sprite2D>(get_node_or_null("anchor/sprite lower"));
    ray_cast_upper = get_node<RayCast2D>("anchor/RayCastUpper");
    ray_cast_lower = get_node<RayCast2D>("anchor/RayCastLower");
    kunai_count_label = Object::cast_to<Label>(
        get_node_or_null("CanvasLayer/KunaiCount")
    );
    item_pickup_label = Object::cast_to<Label>(
        get_node_or_null("CanvasLayer/ItemPickupNotice")
    );
    if (item_pickup_label == nullptr) {
        UtilityFunctions::push_warning("Ninja: no se encontró CanvasLayer/ItemPickupNotice.");
    }

    Ref<Shader> hit_shader;
    hit_shader.instantiate();
    hit_shader->set_code(R"(
        shader_type canvas_item;

        uniform float flash_intensity : hint_range(0.0, 1.0) = 0.0;
        uniform vec4 flash_color : source_color = vec4(1.0, 1.0, 1.0, 1.0);
        uniform float speed_potion_intensity : hint_range(0.0, 1.0) = 0.0;
        uniform vec4 speed_potion_color : source_color = vec4(0.2, 0.75, 1.0, 1.0);
        uniform float invincibility_potion_intensity : hint_range(0.0, 1.0) = 0.0;
        uniform vec4 invincibility_potion_color : source_color = vec4(1.0, 0.85, 0.2, 1.0);

        void fragment() {
            vec4 tex_color = texture(TEXTURE, UV);
            vec3 potion_rgb = mix(tex_color.rgb, speed_potion_color.rgb, speed_potion_intensity);
            potion_rgb = mix(potion_rgb, invincibility_potion_color.rgb, invincibility_potion_intensity);
            vec3 mixed_rgb = mix(potion_rgb, flash_color.rgb, flash_intensity);
            COLOR = vec4(mixed_rgb, tex_color.a);
        }
    )");

    hit_flash_material.instantiate();
    hit_flash_material->set_shader(hit_shader);
    hit_flash_material->set_shader_parameter("flash_intensity", 0.0);
    hit_flash_material->set_shader_parameter("flash_color", Color(1.0, 1.0, 1.0, 1.0));
    hit_flash_material->set_shader_parameter("speed_potion_intensity", 0.0);
    hit_flash_material->set_shader_parameter("speed_potion_color", Color(0.2, 0.75, 1.0, 1.0));
    hit_flash_material->set_shader_parameter("invincibility_potion_intensity", 0.0);
    hit_flash_material->set_shader_parameter("invincibility_potion_color", Color(1.0, 0.85, 0.2, 1.0));
    if (sprite_upper != nullptr) {
        sprite_upper->set_material(hit_flash_material);
    }
    if (sprite_lower != nullptr) {
        sprite_lower->set_material(hit_flash_material);
    }

  //  call_deferred("adjust_camera");
    hurtbox = Object::cast_to<Area2D>(get_node_or_null("Hurtbox"));
    attack_area = Object::cast_to<Area2D>(get_node_or_null("AttackArea"));
    if (attack_area == nullptr) {
        attack_area = Object::cast_to<Area2D>(get_node_or_null("Area2D"));
    }
    attack_collision = Object::cast_to<CollisionShape2D>(
        get_node_or_null("AttackArea/CollisionShape2D")
    );
    if (attack_collision == nullptr) {
        attack_collision = Object::cast_to<CollisionShape2D>(
            get_node_or_null("Area2D/CollisionShape2D")
        );
    }
    interact_area = Object::cast_to<Area2D>(get_node_or_null("InteractArea"));
    // Declara en Pig.h:
// float turn_cooldown = 0.0f;

        // --- AudioStreamPlayer2D references for sound effects ---
    slash_sfx = get_node<AudioStreamPlayer2D>(NodePath("slash sfx"));
    jump_sfx = get_node<AudioStreamPlayer2D>(NodePath("jump sfx"));
    kunai_sfx = get_node<AudioStreamPlayer2D>(NodePath("kunai sfx"));
    hurt_sfx = get_node<AudioStreamPlayer2D>(NodePath("hurt sfx"));


    if (hurtbox != nullptr) {
        Callable callback(this, "_on_hurtbox_area_entered");
        if (!hurtbox->is_connected("area_entered", callback)) {
            hurtbox->connect("area_entered", callback);
        }
    }
    if (attack_area != nullptr) {
        Callable callback(this, "_on_attack_body_entered");
        if (!attack_area->is_connected("body_entered", callback)) {
            attack_area->connect("body_entered", callback);
        }
    }
    if (attack_collision != nullptr) {
        attack_collision->set_deferred("disabled", true);
    }
    if (interact_area != nullptr) {
        Callable entered(this, "_on_interact_area_entered");
        Callable exited(this, "_on_interact_area_exited");
        if (!interact_area->is_connected("area_entered", entered)) {
            interact_area->connect("area_entered", entered);
        }
        if (!interact_area->is_connected("area_exited", exited)) {
            interact_area->connect("area_exited", exited);
        }
    }

    SceneTree *tree = get_tree();
    Node *scene = tree != nullptr ? tree->get_current_scene() : nullptr;
    if (scene != nullptr) {
        Node *inventory = scene->find_child("Inventory", true, false);
        if (inventory != nullptr) {
            Callable callback(this, "_on_item_used");
            if (!inventory->is_connected("item_used", callback)) {
                inventory->connect("item_used", callback);
            }
        }
    }
    update_health_bar();

    if (animation_player_lower && animation_player_upper) {
        animation_player_lower->connect("current_animation_changed", callable_mp(this, &Ninja::_on_lower_animation_changed));
        animation_player_upper->connect("animation_finished", callable_mp(this, &Ninja::_on_upper_animation_finished));
    }

    update_kunai_count_label();
}

void Ninja::_on_lower_animation_changed(const String &animation_name) {
    String current = animation_player_upper->get_current_animation();
    if (current == "attack" || current == "throw" || current == "hit" || current == "dead") {
        return;
    }
    animation_player_upper->play(animation_name);
}

void Ninja::_on_upper_animation_finished(const String &animation_name) {
    if (animation_name == "attack") {
        is_attacking = false;
        if (attack_collision != nullptr) {
            attack_collision->set_deferred("disabled", true);
        }
    } else if (animation_name == "throw") {
        is_throwing = false;
        kunai_thrown = false;
        throw_time = 0.0;
    } else if (animation_name == "hit") {
        is_hit = false;
    } else if (animation_name == "dead") {
        return;
    } else {
        return;
    }
    animation_player_upper->play(animation_player_lower->get_current_animation());
    animation_player_upper->seek(animation_player_lower->get_current_animation_position());
}

void Ninja::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    update_hit_flash(delta);
    if (attack_cooldown_remaining > 0.0) {
        attack_cooldown_remaining = std::max(0.0, attack_cooldown_remaining - delta);
    }
    if (invincibility_remaining > 0.0) {
        invincibility_remaining = std::max(0.0, invincibility_remaining - delta);
    }
    update_item_pickup_notice(delta);
    if (speed_boost_remaining > 0.0) {
        speed_boost_remaining -= delta;
        if (speed_boost_remaining <= 0.0) {
            speed_boost_remaining = 0.0;
            speed_multiplier = 1.0;
        }
    }
    update_potion_visual_effect();
    if (is_dead) {
        apply_friction(delta);
        apply_gravity(delta);
        move_and_slide();
        return;
    }

    Input *input = Input::get_singleton();
    Vector2 vel = get_velocity();

    switch (state) {
        case MOVE: {
            if (is_hit) {
                apply_gravity(delta);
                move_and_slide();
                break;
            }
            coyote_time -= delta;

            double x_input = input->get_axis("ui_left", "ui_right");
            set_facing(x_input);

            apply_gravity(delta);
            vel = get_velocity(); // refresh after apply_gravity

            if (input->is_action_just_pressed("ui_accept") && (is_on_floor() || coyote_time > 0.0)) {
                jump();
                vel = get_velocity();
            }

            if (input->is_action_just_pressed("atack") &&
                !is_attacking && !is_throwing && attack_cooldown_remaining <= 0.0) {
                is_attacking = true;
                ++attacks_since_cooldown;
                if (attacks_since_cooldown >= ATTACKS_PER_COOLDOWN) {
                    attacks_since_cooldown = 0;
                    attack_cooldown_remaining = ATTACK_COOLDOWN_DURATION;
                }
                animation_player_upper->play("attack");
                if (attack_collision != nullptr && attack_area != nullptr) {
                    attack_collision->set_deferred("disabled", false);
                    TypedArray<Node2D> overlapping = attack_area->get_overlapping_bodies();
                    for (int i = 0; i < overlapping.size(); i++) {
                        evaluate_attack_body(Object::cast_to<Node>(overlapping[i]));
                    }
                }
                if (slash_sfx != nullptr) {
                    slash_sfx->play();
                }
            }

            if (input->is_action_just_pressed("lanzar_kunai") && !is_attacking) {
                if (kunai_count > 0) {
                    is_throwing = true;
                    kunai_thrown = false;
                    throw_time = 0.0;
                    animation_player_upper->play("throw");

                    if (kunai_sfx != nullptr) {
                         kunai_sfx->play();
                     }

                } else {
                    UtilityFunctions::print("No quedan kunais.");
                }
            }
            if (is_throwing) {
                throw_time += delta;
                if (!kunai_thrown && throw_time >= 0.1) {
                    launch_kunai();
                    kunai_thrown = true;
                }
                vel.x = 0.0;
                set_velocity(vel);
                move_and_slide();
                break;
            }
            if (is_attacking) {
                vel.x = 0.0;
                set_velocity(vel);
            }

            if (x_input == 0.0) {
                apply_friction(delta);
                if (!is_attacking && !is_throwing) {
                    animation_player_lower->play("stand");
                }
            } else {
                accelerate_horizontal(x_input, delta);
                if (!is_attacking && !is_throwing) {
                    animation_player_lower->play("run");
                }
            }

            if (!is_on_floor()) {
                animation_player_lower->play("jump");
            }
            if (input->is_action_just_pressed("interact") && current_interactable != nullptr &&
                current_interactable->has_method("interact")) {
                current_interactable->call("interact");
            }

            bool was_on_floor = is_on_floor();
            move_and_slide();
            vel = get_velocity();

            if (was_on_floor && !is_on_floor() && vel.y >= 0.0) {
                coyote_time = 0.05;
            }
            if (ray_cast_upper != nullptr && ray_cast_lower != nullptr) {
                ray_cast_upper->force_raycast_update();
                ray_cast_lower->force_raycast_update();
            }
            if (anchor != nullptr && anchor->get_scale().x < 0.0 && !is_on_floor()) {
        
            }
            if (should_climb()) {
                animation_player_upper->play("hang");
                state = CLIMB;
            }
            break;
        }

        case CLIMB: {
            Vector2 wall_normal = get_wall_normal();

            double y_axis = input->get_axis("ui_up", "ui_down");
            double x_axis = input->get_axis("ui_left", "ui_right");

            vel.x = 0.0;
            vel.y = y_axis * max_speed * 0.8;
            set_velocity(vel);

            move_and_slide();

            if (y_axis != 0.0) {
                animation_player_lower->play("climb");
            } else {
                animation_player_lower->play("hang");
            }

            bool request_detach = (Math::sign(x_axis) == wall_normal.x);
            bool request_wall_jump = (
                (request_detach || input->is_action_just_pressed("ui_accept"))
                && !input->is_action_pressed("ui_down")
            );

            if (request_wall_jump) {
                vel = get_velocity();
                vel.x = wall_normal.x * max_speed;
                set_velocity(vel);

                set_facing(vel.x);

                jump();
                state = MOVE;
            }

            if (!should_climb() || request_detach) {
                if (input->is_action_pressed("ui_up")) {
                    jump();
                }
                state = MOVE;
            }
            break;
        }
    }
}

void Ninja::jump() {
    Vector2 vel = get_velocity();
    vel.y = -jump_amount;
    set_velocity(vel);
    if (jump_sfx != nullptr) 
    {
        jump_sfx->play();
    }
}

void Ninja::set_facing(double direction) {
    if (direction == 0.0) {
        return;
    }

    const double facing = UtilityFunctions::sign(direction);
    Vector2 anchor_scale = anchor->get_scale();
    anchor_scale.x = facing;
    anchor->set_scale(anchor_scale);

    if (attack_area != nullptr) {
        Vector2 area_scale = attack_area->get_scale();
        area_scale.x = std::abs(area_scale.x) * facing;
        attack_area->set_scale(area_scale);
    }

    if (interact_area != nullptr) {
        Vector2 area_scale = interact_area->get_scale();
        area_scale.x = std::abs(area_scale.x) * facing;
        interact_area->set_scale(area_scale);
    }
}

void Ninja::accelerate_horizontal(double horizontal_direction, double delta) {
    double accel_amount = is_on_floor() ? acceleration : air_acceleration;
    Vector2 vel = get_velocity();
    vel.x = UtilityFunctions::move_toward(
        vel.x,
        max_speed * speed_multiplier * horizontal_direction,
        accel_amount * delta
    );
    set_velocity(vel);
}

void Ninja::apply_friction(double delta) {
    double fric_amount = is_on_floor() ? friction : air_friction;
    Vector2 vel = get_velocity();
    vel.x = UtilityFunctions::move_toward(vel.x, 0.0, fric_amount * delta);
    set_velocity(vel);
}

void Ninja::apply_gravity(double delta) {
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

bool Ninja::should_climb() const {
    if (ray_cast_upper == nullptr || ray_cast_lower == nullptr || is_on_floor()) {
        return false;
    }
    if (!ray_cast_upper->is_colliding() || !ray_cast_lower->is_colliding()) {
        return false;
    }

    Object *collider_up = ray_cast_upper->get_collider();
    Object *collider_low = ray_cast_lower->get_collider();
    if (collider_up == nullptr || collider_low == nullptr) {
        return false;
    }

    Node *node_up = Object::cast_to<Node>(collider_up);
    Node *node_low = Object::cast_to<Node>(collider_low);
    if ((node_up != nullptr && (node_up->is_in_group("enemy") || node_up->is_in_group("bandido"))) ||
        (node_low != nullptr && (node_low->is_in_group("enemy") || node_low->is_in_group("bandido")))) {
        return false;
    }

    // Evita engancharse a suelos o techos planos: una pared vertical tiene normal casi horizontal
    Vector2 normal_up = ray_cast_upper->get_collision_normal();
    Vector2 normal_low = ray_cast_lower->get_collision_normal();
    if (std::abs(normal_up.x) < 0.7f || std::abs(normal_low.x) < 0.7f) {
        return false;
    }

    return true;
}
void Ninja::adjust_camera() {
    Camera2D *cam = get_node<Camera2D>(NodePath("Camera2D"));
    if (cam == nullptr || get_tree() == nullptr || get_tree()->get_current_scene() == nullptr) {
        return;
    }

    TileMapLayer *tilemap = Object::cast_to<TileMapLayer>(
        get_tree()->get_current_scene()->find_child("Paredes", true, false)
    );
    UtilityFunctions::print("se llego hasta aca");

    if (tilemap != nullptr && tilemap->get_tile_set().is_valid()) {
        Rect2i used_rect = tilemap->get_used_rect();
        Vector2i tile_size = tilemap->get_tile_set()->get_tile_size();
        UtilityFunctions::print("size: ", tile_size.x, ", ", tile_size.y);
        Vector2 zoom(6.0f, 6.0f);
        cam->set_zoom(zoom);

        if (used_rect.size.x > 0 && used_rect.size.y > 0) {
            Vector2 local_top_left = Vector2(used_rect.position * tile_size);
            Vector2 local_bottom_right = Vector2((used_rect.position + used_rect.size) * tile_size);

            Vector2 global_top_left = tilemap->to_global(local_top_left);
            Vector2 global_bottom_right = tilemap->to_global(local_bottom_right);


            int32_t left = static_cast<int32_t>(Math::floor(global_top_left.x));
            int32_t top = static_cast<int32_t>(Math::floor(global_top_left.y));
            int32_t right = static_cast<int32_t>(Math::ceil(global_bottom_right.x));
            int32_t bottom = static_cast<int32_t>(Math::ceil(global_bottom_right.y));

            // Tamaño visible en unidades de mundo según el viewport y el zoom
            Vector2 visible_world_size = get_viewport()->get_visible_rect().size / zoom;
            float map_width = static_cast<float>(right - left);
            float map_height = static_cast<float>(bottom - top);

            // Si el mapa es más estrecho que la vista, centra horizontalmente
            if (map_width < visible_world_size.x) {
                int32_t center_x = (left + right) / 2;
                int32_t half_w = static_cast<int32_t>(Math::ceil(visible_world_size.x * 0.5f));
                left = center_x - half_w;
                right = center_x + half_w;
            }

            // Si el mapa es más bajo que la vista, centra verticalmente
            if (map_height < visible_world_size.y) {
                int32_t center_y = (top + bottom) / 2;
                int32_t half_h = static_cast<int32_t>(Math::ceil(visible_world_size.y * 0.5f));
                top = center_y - half_h;
                bottom = center_y + half_h;
            }

            cam->set_limit(SIDE_LEFT, static_cast<int32_t>(Math::floor(global_top_left.x)));
            cam->set_limit(SIDE_TOP, static_cast<int32_t>(Math::floor(global_top_left.y)));
            cam->set_limit(SIDE_RIGHT, static_cast<int32_t>(Math::ceil(global_bottom_right.x)));
            cam->set_limit(SIDE_BOTTOM, static_cast<int32_t>(Math::ceil(global_bottom_right.y)));
        }

        // Ajusta el zoom a lo que necesite tu pixel art (por ejemplo 3.0f o 3.5f)
        cam->set_zoom(Vector2(3.0f, 3.0f));
    } else {
        UtilityFunctions::print("esta vacio");
    }
}
   


void Ninja::set_health(int p_health) {
    health = std::max(0, std::min(p_health, 100));
    update_health_bar();
}

int Ninja::get_health() const {
    return health;
}

bool Ninja::heal(int amount) {
    if (is_dead || amount <= 0 || health >= 100) {
        return false;
    }
    set_health(health + amount);
    return true;
}

bool Ninja::apply_speed_boost(double bonus, double duration) {
    if (is_dead || bonus <= 0.0 || duration <= 0.0) {
        return false;
    }
    speed_multiplier = 1.0 + bonus;
    speed_boost_remaining = duration;
    update_potion_visual_effect();
    return true;
}

int Ninja::add_kunai_ammo(int amount) {
    if (is_dead || amount <= 0 || kunai_count >= MAX_KUNAI_COUNT) {
        return 0;
    }

    const int amount_added = std::min(amount, MAX_KUNAI_COUNT - kunai_count);
    kunai_count += amount_added;
    update_kunai_count_label();
    return amount_added;
}

int Ninja::get_kunai_count() const {
    return kunai_count;
}

void Ninja::update_kunai_count_label() {
    if (!is_inside_tree()) {
        return;
    }
    if (kunai_count_label == nullptr) {
        kunai_count_label = Object::cast_to<Label>(
            get_node_or_null("CanvasLayer/KunaiCount")
        );
    }
    if (kunai_count_label != nullptr) {
        kunai_count_label->set_text(
            String("Kunais: ") + String::num_int64(kunai_count)
        );
    }
}

void Ninja::_on_item_used(const Ref<ItemData> &item) {
    if (item.is_null()) {
        return;
    }
    if (item->get_item_type() == ItemData::TYPE_HEAL_POTION) {
        const int amount = static_cast<int>(std::ceil(100.0 * item->get_effect_value()));
        heal(amount);
    } else if (item->get_item_type() == ItemData::TYPE_SPEED_POTION) {
        apply_speed_boost(item->get_effect_value(), item->get_duration());
    } else if (item->get_item_type() == ItemData::TYPE_INVINCIBILITY_POTION) {
        PocionInvencibilidad::aplicar(this, item);
    }
}

void Ninja::show_item_pickup(const Ref<ItemData> &item, int amount) {
    if (item.is_null() || amount <= 0) {
        return;
    }
    if (item_pickup_label == nullptr) {
        item_pickup_label = Object::cast_to<Label>(
            get_node_or_null("CanvasLayer/ItemPickupNotice")
        );
    }
    if (item_pickup_label == nullptr) {
        UtilityFunctions::push_warning("Ninja: no se puede mostrar el objeto recogido porque falta ItemPickupNotice.");
        return;
    }

    String item_name = item->get_display_name();
    if (item_name.is_empty()) {
        item_name = item->get_item_id();
    }
    if (item_name.is_empty()) {
        UtilityFunctions::push_warning("Ninja: el objeto recogido no tiene nombre ni ID.");
        return;
    }

    String notice = item_name;
    if (amount > 1) {
        notice += String(" x") + String::num_int64(amount);
    }
    item_pickup_label->set_text(notice);
    item_pickup_label->set_visible(true);
    item_pickup_notice_remaining = ITEM_PICKUP_NOTICE_DURATION;
}

void Ninja::update_item_pickup_notice(double delta) {
    if (item_pickup_notice_remaining <= 0.0) {
        return;
    }

    item_pickup_notice_remaining = std::max(0.0, item_pickup_notice_remaining - delta);
    if (item_pickup_notice_remaining == 0.0 && item_pickup_label != nullptr) {
        item_pickup_label->set_visible(false);
    }
}

bool Ninja::aplicar_invencibilidad(double duration) {
    if (is_dead || duration <= 0.0) {
        return false;
    }

    invincibility_remaining = duration;
    update_potion_visual_effect();
    return true;
}

void Ninja::update_potion_visual_effect() {
    if (hit_flash_material.is_null()) {
        return;
    }

    hit_flash_material->set_shader_parameter(
        "speed_potion_intensity",
        speed_boost_remaining > 0.0 ? 0.5 : 0.0
    );
    hit_flash_material->set_shader_parameter(
        "invincibility_potion_intensity",
        invincibility_remaining > 0.0 ? 0.5 : 0.0
    );
}

void Ninja::update_health_bar() {
    if (!is_inside_tree()) {
        return;
    }
    if (health_bar == nullptr && !health_bar_path.is_empty()) {
        health_bar = Object::cast_to<TextureProgressBar>(
            get_node_or_null(health_bar_path)
        );
    }
    if (health_bar != nullptr) {
        health_bar->set_value(static_cast<double>(health));
    }
}

void Ninja::damage_player(int damage, Node2D *source) {
    if (is_dead || damage <= 0 || invincibility_remaining > 0.0) {
        return;
    }
    set_health(health - damage);
    if (health <= 0) {
        const double direction = get_knockback_direction(source);
        set_velocity(Vector2(direction * 180.0, -300.0));
        is_dead = true;
        game_over();
        return;
    }
    /*    if (hurt_sfx != nullptr) {
        hurt_sfx->play();
    }*/
 
    HitPlayer(source);
}

void Ninja::_on_hurtbox_area_entered(Area2D *area) {
    if (area == nullptr) {
        return;
    }
    Node *parent = area->get_parent();
    if (parent != nullptr && (parent->is_in_group("enemy") || parent->is_in_group("bandido"))) {
        Variant damage_value = parent->get("damage");
        const int damage = damage_value.get_type() != Variant::NIL
            ? int(damage_value)
            : 10;
        damage_player(damage, Object::cast_to<Node2D>(parent));
    }
}

void Ninja::HitPlayer(Node2D *source) {
    if (is_dead) {
        return;
    }
    is_hit = true;
    is_attacking = false;
    is_throwing = false;
    if (attack_collision != nullptr) {
        attack_collision->set_deferred("disabled", true);
    }

    const double direction = get_knockback_direction(source);
    set_velocity(Vector2(direction * 50.0, -200.0));
    trigger_hit_flash(0.12);

    if (animation_player_upper != nullptr) {
        animation_player_upper->play("hit");
    }
}

void Ninja::trigger_hit_flash(double duration) {
    hit_flash_timer = std::max(0.0, duration);
    if (hit_flash_material.is_valid()) {
        hit_flash_material->set_shader_parameter("flash_intensity", hit_flash_timer > 0.0 ? 1.0 : 0.0);
    }
}

void Ninja::update_hit_flash(double delta) {
    if (hit_flash_timer <= 0.0) {
        return;
    }

    hit_flash_timer = std::max(0.0, hit_flash_timer - delta);
    if (hit_flash_timer == 0.0 && hit_flash_material.is_valid()) {
        hit_flash_material->set_shader_parameter("flash_intensity", 0.0);
    }
}

double Ninja::get_knockback_direction(Node2D *source) const {
    double direction = 0.0;
    if (source != nullptr) {
        double difference = get_global_position().x - source->get_global_position().x;
        if (std::abs(difference) > 0.5) {
            direction = difference > 0.0 ? 1.0 : -1.0;
        }
    }
    if (direction == 0.0) {
        direction = anchor != nullptr && anchor->get_scale().x > 0.0 ? -1.0 : 1.0;
    }
    return direction;
}

void Ninja::hit_lava(double impulse_y) {
    if (is_dead) {
        return;
    }
    is_hit = true;
    UtilityFunctions::print(impulse_y);
    Vector2 velocity = get_velocity();
    velocity.y = impulse_y;
    set_velocity(velocity);
    is_attacking = false;
    is_throwing = false;
    if (attack_collision != nullptr) {
        attack_collision->set_deferred("disabled", true);
    }
    if (animation_player_upper != nullptr) {
        animation_player_upper->play("hit");
    }
}

void Ninja::_on_attack_body_entered(Node *body) {
    evaluate_attack_body(body);
}

void Ninja::evaluate_attack_body(Node *body) {
    if (body != nullptr &&
        (body->is_in_group("enemy") || body->is_in_group("bandido")) &&
        body->has_method("damage_enemy")) {
        body->call("damage_enemy", 20, this);
    }
}

void Ninja::_on_interact_area_entered(Area2D *area) {
    if (area != nullptr) {
        current_interactable = area->get_parent();
    }
}

void Ninja::_on_interact_area_exited(Area2D *area) {
    if (area != nullptr && current_interactable == area->get_parent()) {
        current_interactable = nullptr;
    }
}

void Ninja::launch_kunai() {
   if (kunai_count <= 0) {
        return;
    }
   if (!kunai_scene.is_valid()) {
        UtilityFunctions::push_error("Ninja: la escena del kunai no esta cargada");
        return;
    }
    Node *instance = kunai_scene->instantiate();
    Node2D *kunai = Object::cast_to<Node2D>(instance);
    if (kunai == nullptr) {
        UtilityFunctions::push_error("Ninja: el kunai debe tener un nodo raiz Node2D");
        if (instance != nullptr) {
            instance->queue_free();
        }
        return;
    }

    const double direction = (anchor != nullptr && anchor->get_scale().x < 0.0) ? -1.0 : 1.0;

    // 1. Primero agregar al árbol para que _ready() no sobrescriba nada
    Node *parent = get_parent();
    if (parent != nullptr) {
        parent->add_child(kunai);
    } else {
        add_child(kunai);
    }

    // 2. Posicionar después de agregarlo
    kunai->set_global_position(get_global_position() + Vector2(direction * 35.0, -5.0));

    Kunai *kunai_body = Object::cast_to<Kunai>(kunai);
    if (kunai_body != nullptr) {
        kunai_body->set_es_del_jugador(true);
        kunai_body->set_direccion(Vector2(direction, 0.0));
        --kunai_count;
        update_kunai_count_label();
        return;
    }

    UtilityFunctions::push_error("Ninja: la escena del kunai debe usar la clase Kunai.");
    kunai->queue_free();
}

void Ninja::set_kunai_scene_path() {
    kunai_scene_path = NodePath("res://Scenes/Player/Kunai.tscn");
    if (!Engine::get_singleton()->is_editor_hint() ) {
        kunai_scene = ResourceLoader::get_singleton()->load(String(kunai_scene_path));
    }
}

NodePath Ninja::get_kunai_scene_path() const {
    return kunai_scene_path;
}

void Ninja::set_health_bar_path(const NodePath &path) {
    health_bar_path = path;
    health_bar = nullptr;
    update_health_bar();
}

NodePath Ninja::get_health_bar_path() const {
    return health_bar_path;
}

void Ninja::add_score(int amount) {
    score += amount;
    Node *scene = get_tree() != nullptr ? get_tree()->get_current_scene() : nullptr;
    Node *score_owner = scene;
    if (score_owner != nullptr && !score_owner->has_method("add_score")) {
        score_owner = score_owner->find_child("SetDePrueba", true, false);
    }
    if (score_owner != nullptr && score_owner != this && score_owner->has_method("add_score")) {
        score_owner->call("add_score", amount);
    }
}

int Ninja::get_score() const {
    return score;
}

void Ninja::game_over() {
    if (anchor != nullptr) {
        anchor->set_rotation_degrees(90.0);
    }
    if (attack_collision != nullptr) {
        attack_collision->set_deferred("disabled", true);
    }
    
    if (animation_player_lower != nullptr) {
        animation_player_lower->play("stand");
    }
    if (animation_player_upper != nullptr) {
        animation_player_upper->play("dead");
    }

    Node *transition = get_node_or_null("/root/SceneTransitionGlobal");
    if (transition != nullptr) {
        int final_score = score;
        Node *scene = get_tree() != nullptr ? get_tree()->get_current_scene() : nullptr;
        Node *score_owner = scene;
        if (score_owner != nullptr && !score_owner->has_method("get_score")) {
            score_owner = score_owner->find_child("SetDePrueba", true, false);
        }
        if (score_owner != nullptr && score_owner->has_method("get_score")) {
            final_score = int(score_owner->call("get_score"));
        }
        transition->set("pending_score", final_score);
        transition->call("fade_to_scene", "res://Scenes/Game/game_over.tscn", 1.33, 0.25);
    } else {
        UtilityFunctions::push_error("Ninja: no se encontro SceneTransitionGlobal");
    }
}

// --- Getters & Setters ---
void Ninja::set_state(State p_state) { state = p_state; }
Ninja::State Ninja::get_state() const { return state; }
void Ninja::set_max_speed(double p_val) { max_speed = p_val; }
double Ninja::get_max_speed() const { return max_speed; }
void Ninja::set_acceleration(double p_val) { acceleration = p_val; }
double Ninja::get_acceleration() const { return acceleration; }
void Ninja::set_air_acceleration(double p_val) { air_acceleration = p_val; }
double Ninja::get_air_acceleration() const { return air_acceleration; }
void Ninja::set_friction(double p_val) { friction = p_val; }
double Ninja::get_friction() const { return friction; }
void Ninja::set_air_friction(double p_val) { air_friction = p_val; }
double Ninja::get_air_friction() const { return air_friction; }
void Ninja::set_up_gravity(double p_val) { up_gravity = p_val; }
double Ninja::get_up_gravity() const { return up_gravity; }
void Ninja::set_down_gravity(double p_val) { down_gravity = p_val; }
double Ninja::get_down_gravity() const { return down_gravity; }
void Ninja::set_jump_amount(double p_val) { jump_amount = p_val; }
double Ninja::get_jump_amount() const { return jump_amount; }