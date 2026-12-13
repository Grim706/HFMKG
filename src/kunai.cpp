// kunai.cpp
#include "kunai.hpp"
#include <godot_cpp/classes/engine.hpp>

using namespace godot;

void Kunai::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_speed", "p_speed"), &Kunai::set_speed);
    ClassDB::bind_method(D_METHOD("get_speed"), &Kunai::get_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed"), "set_speed", "get_speed");

    ClassDB::bind_method(D_METHOD("set_vel", "p_vel"), &Kunai::set_vel);
    ClassDB::bind_method(D_METHOD("get_vel"), &Kunai::get_vel);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "vel"), "set_vel", "get_vel");
}

void Kunai::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    move_local_x(vel * speed * delta);
}

void Kunai::set_speed(double p_speed) { speed = p_speed; }
double Kunai::get_speed() const { return speed; }

void Kunai::set_vel(double p_vel) { vel = p_vel; }
double Kunai::get_vel() const { return vel; }