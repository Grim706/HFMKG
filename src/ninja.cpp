// ninja.cpp
#include "ninja.hpp"
#include "kunai.hpp"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/core/math.hpp>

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
}

void Ninja::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    kunai_scene = ResourceLoader::get_singleton()->load("res://Scenes/kunai.tscn");

    animation_player_upper = get_node<AnimationPlayer>("AnimationPlayer upper");
    animation_player_lower = get_node<AnimationPlayer>("AnimationPlayer lower");
    anchor = get_node<Node2D>("anchor");
    ray_cast_upper = get_node<RayCast2D>("anchor/RayCastUpper");
    ray_cast_lower = get_node<RayCast2D>("anchor/RayCastLower");

    if (animation_player_lower && animation_player_upper) {
        animation_player_lower->connect("current_animation_changed", callable_mp(this, &Ninja::_on_lower_animation_changed));
        animation_player_upper->connect("animation_finished", callable_mp(this, &Ninja::_on_upper_animation_finished));
    }
}

void Ninja::_on_lower_animation_changed(const String &animation_name) {
    String current = animation_player_upper->get_current_animation();
    if (current == "attack" || current == "throw") {
        return;
    }
    animation_player_upper->play(animation_name);
}

void Ninja::_on_upper_animation_finished(const String &animation_name) {
    if (animation_name != "attack" && animation_name != "throw") {
        return;
    }
    animation_player_upper->play(animation_player_lower->get_current_animation());
    animation_player_upper->seek(animation_player_lower->get_current_animation_position());
}

void Ninja::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Input *input = Input::get_singleton();
    Vector2 vel = get_velocity();

    switch (state) {
        case MOVE: {
            coyote_time -= delta;

            double x_input = input->get_axis("move_left", "move_right");

            apply_gravity(delta);
            vel = get_velocity(); // refresh after apply_gravity

            if (input->is_action_just_pressed("jump") && (is_on_floor() || coyote_time > 0.0)) {
                jump();
                vel = get_velocity();
            }

            if (input->is_action_just_pressed("attack")) {
                animation_player_upper->play("attack");
            }

            if (input->is_action_just_pressed("throw")) {
                animation_player_upper->play("throw");

                if (kunai_scene.is_valid()) {
                    Node *instance = kunai_scene->instantiate();
                    Kunai *k = Object::cast_to<Kunai>(instance);
                    if (k) {
                        k->set_global_position(anchor->get_global_position());
                        k->set_vel(-anchor->get_scale().x);
                        get_parent()->add_child(k);
                    }
                }
            }

            if (x_input == 0.0) {
                apply_friction(delta);
                animation_player_lower->play("stand");
            } else {
                accelerate_horizontal(x_input, delta);
                Vector2 s = anchor->get_scale();
                s.x = UtilityFunctions::sign(-x_input);
                anchor->set_scale(s);
                animation_player_lower->play("run");
            }

            if (!is_on_floor()) {
                animation_player_lower->play("jump");
            }

            bool was_on_floor = is_on_floor();
            move_and_slide();
            vel = get_velocity();

            if (was_on_floor && !is_on_floor() && vel.y >= 0.0) {
                coyote_time = 0.05;
            }

            if (should_climb()) {
                animation_player_upper->play("hang");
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

            if (y_axis != 0.0) {
                animation_player_lower->play("climb");
            } else {
                animation_player_lower->play("hang");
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

                Vector2 s = anchor->get_scale();
                s.x = UtilityFunctions::sign(vel.x);
                anchor->set_scale(s);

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

void Ninja::jump() {
    Vector2 vel = get_velocity();
    vel.y = -jump_amount;
    set_velocity(vel);
}

void Ninja::accelerate_horizontal(double horizontal_direction, double delta) {
    double accel_amount = is_on_floor() ? acceleration : air_acceleration;
    Vector2 vel = get_velocity();
    vel.x = UtilityFunctions::move_toward(vel.x, max_speed * horizontal_direction, accel_amount * delta);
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
    return ray_cast_upper->is_colliding()
        && ray_cast_lower->is_colliding()
        && !is_on_floor();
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