#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/rigid_body2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include "item_data.h"
using namespace godot;

class ItemPickup  : public RigidBody2D {
    GDCLASS(ItemPickup , RigidBody2D);

private:
    Ref<ItemData> item_data;
    int value = 1;
    bool collected = false;

protected:
    static void _bind_methods();

public:
    void _ready() override;

    void set_item_data(const Ref<ItemData> &p_item_data);
    Ref<ItemData> get_item_data() const;

    void set_value(int p_value);
    int get_value() const;

   void _on_body_entered(Node2D *p_body);
};