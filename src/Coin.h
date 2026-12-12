#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/rigid_body2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/engine.hpp>

using namespace godot;

class Coin : public RigidBody2D {
    GDCLASS(Coin, RigidBody2D);

private:
    int value = 1;
    bool collected = false;

protected:
    static void _bind_methods();

public:
    void _ready() override;

    void set_value(int p_value);
    int get_value() const;

    void _on_pickup_body_entered(Node2D *p_body);
};