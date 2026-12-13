// kunai.cpp
#include "kunai.hpp"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>

using namespace godot;

void Kunai::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_speed", "p_speed"), &Kunai::set_speed);
    ClassDB::bind_method(D_METHOD("get_speed"), &Kunai::get_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed"), "set_speed", "get_speed");

    ClassDB::bind_method(D_METHOD("set_vel", "p_vel"), &Kunai::set_vel);
    ClassDB::bind_method(D_METHOD("get_vel"), &Kunai::get_vel);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "vel"), "set_vel", "get_vel");

    ClassDB::bind_method(D_METHOD("_on_hitbox_body_entered", "body"), &Kunai::_on_hitbox_body_entered);
}

void Kunai::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Area2D *hitbox = get_node<Area2D>(NodePath("Hitbox"));
    if (hitbox != nullptr) {
        Callable cb(this, "_on_hitbox_body_entered");
        if (!hitbox->is_connected("body_entered", cb)) {
            hitbox->connect("body_entered", cb);
        }
    }
}

void Kunai::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    move_local_x(vel * speed * delta);
}

void Kunai::_on_hitbox_body_entered(Node *body) {
    if (body == nullptr) {
        return;
    }

    if (body->is_in_group("enemy") || body->is_in_group("bandido")) {
        if (body->has_method("damage_enemy")) {
            body->call("damage_enemy", damage, this);
        }
        call_deferred("queue_free");
    }
}

void Kunai::set_speed(double p_speed) { speed = p_speed; }
double Kunai::get_speed() const { return speed; }

void Kunai::set_vel(double p_vel) { vel = p_vel; }
double Kunai::get_vel() const { return vel; }