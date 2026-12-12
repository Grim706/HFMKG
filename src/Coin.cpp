// En Coin.cpp
#include "Coin.h"
#include <godot_cpp/classes/scene_tree.hpp>

using namespace godot;

void Coin::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_value"), &Coin::set_value);
    ClassDB::bind_method(D_METHOD("get_value"), &Coin::get_value);
}

void Coin::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    set_lock_rotation_enabled(true);

    Area2D *pickup = Object::cast_to<Area2D>(find_child("PickupArea", true, false));
    if (pickup != nullptr) {
        pickup->connect("body_entered", Callable(this, "_on_pickup_body_entered"));
    }
}

void Coin::_on_pickup_body_entered(Node2D *p_body) {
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

void Coin::set_value(int p_value) {
    value = (p_value > 0) ? p_value : 1;
}

int Coin::get_value() const {
    return value;
}