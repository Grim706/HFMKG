#include "PuertaAutomatica.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void PuertaAutomatica::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_body_entered", "body"), &PuertaAutomatica::_on_body_entered);
}

void PuertaAutomatica::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Callable enter_cb(this, "_on_body_entered");
    if (!is_connected("body_entered", enter_cb)) {
        connect("body_entered", enter_cb);
    }
}

void PuertaAutomatica::_on_body_entered(Node *body) {
    if (transicion_iniciada || body == nullptr || !body->is_in_group("Player")) {
        return;
    }

    Node *escena_actual = get_tree()->get_current_scene();
    if (escena_actual == nullptr) {
        UtilityFunctions::push_error("PuertaAutomatica: no se encontro la escena actual.");
        return;
    }

    Node *game_manager = escena_actual->has_method("CambiarMapa")
        ? escena_actual
        : escena_actual->find_child("GameManager", true, false);
    if (game_manager == nullptr || !game_manager->has_method("CambiarMapa")) {
        UtilityFunctions::push_error("PuertaAutomatica: no se encontro GameManager con CambiarMapa.");
        return;
    }

    transicion_iniciada = true;
    game_manager->call_deferred("CambiarMapa");
}
