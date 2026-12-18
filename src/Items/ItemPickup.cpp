// En ItemPickup.cpp
#include "ItemPickup.h"
#include <godot_cpp/classes/scene_tree.hpp>
#include "inventory.h"
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void ItemPickup::_bind_methods() {
ClassDB::bind_method(D_METHOD("set_item_data", "item_data"), &ItemPickup::set_item_data);
    ClassDB::bind_method(D_METHOD("get_item_data"), &ItemPickup::get_item_data);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "item_data", PROPERTY_HINT_RESOURCE_TYPE, "ItemData"), "set_item_data", "get_item_data");

    ClassDB::bind_method(D_METHOD("set_value", "value"), &ItemPickup::set_value);
    ClassDB::bind_method(D_METHOD("get_value"), &ItemPickup::get_value);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "value"), "set_value", "get_value");

    ClassDB::bind_method(D_METHOD("_on_body_entered", "body"), &ItemPickup::_on_body_entered);
}

void ItemPickup::_ready() {
    UtilityFunctions::print("se ejecuto el ItemPickup");
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
   // connect("body_entered", Callable(this, "_on_body_entered"));
    set_lock_rotation_enabled(true);

    Area2D *area = get_node<Area2D>(NodePath("PickupArea"));
    if (area != nullptr) {
        area->connect("body_entered", Callable(this, "_on_body_entered"));
    }
}
/*
void ItemPickup::_on_body_entered(Node2D *p_body) {
    if (p_body == nullptr || p_body->get_name() != StringName("Player")) {
        return;
    }

    // Evitar doble recogida en el mismo frame
    set_deferred("freeze", true);
    hide();

    // Ejemplo: sumar score en SetDePrueba / escena actual si expone add_score o get_score/set_score
    SceneTree *tree = get_tree();
    if (tree != nullptr && tree->get_current_scene() != nullptr) {
        Node *scene = tree->get_current_scene();
        if (scene->has_method("add_score")) {
            scene->call("add_score", 1);
        }
    }

    queue_free();
}
*/
void ItemPickup::set_item_data(const Ref<ItemData> &p_item_data) {
    item_data = p_item_data;
}

Ref<ItemData> ItemPickup::get_item_data() const {
    return item_data;
}

void ItemPickup::set_value(int p_value) {
    value = p_value;
}

int ItemPickup::get_value() const {
    return value;
}

void ItemPickup::_on_body_entered(Node2D *p_body) {
    if (collected || p_body == nullptr) {
        return;
    }
    UtilityFunctions::print("ItemPickup::_on_body_entered: body name: " + p_body->get_name());

    if (!p_body->is_in_group("Player")) {
        return;
    }

    if (item_data.is_valid() &&
        item_data->get_item_type() == ItemData::TYPE_KUNAI_AMMO) {
        if (!p_body->has_method("add_kunai_ammo")) {
            return;
        }

        const int amount_added = int(p_body->call("add_kunai_ammo", value));
        if (amount_added > 0) {
            if (p_body->has_method("show_item_pickup")) {
                p_body->call("show_item_pickup", item_data, amount_added);
            }
            collected = true;
            queue_free();
        }
        return;
    }

    Inventory *inv = p_body->get_node<Inventory>(NodePath("Inventory"));
    if (inv == nullptr) {
        return;
    }

    if (inv->add_item(item_data, value)) {
        if (p_body->has_method("show_item_pickup")) {
            p_body->call("show_item_pickup", item_data, value);
        }
        collected = true;
        queue_free();
    }
}