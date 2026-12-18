#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include "Puerta.h"

using namespace godot;

void Puerta::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_body_entered", "body"), &Puerta::_on_body_entered);
    ClassDB::bind_method(D_METHOD("_on_body_exited", "body"), &Puerta::_on_body_exited);
}

// En Puerta.h (miembros privados sugeridos):
// bool player_en_puerta = false;
// bool ya_activada = false;
Puerta::Puerta() {}
Puerta::~Puerta() {}
void Puerta::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Callable enter_cb(this, "_on_body_entered");
    if (!is_connected("body_entered", enter_cb)) {
        connect("body_entered", enter_cb);
    }

    Callable exit_cb(this, "_on_body_exited");
    if (!is_connected("body_exited", exit_cb)) {
        connect("body_exited", exit_cb);
    }

    set_process(true);
}

void Puerta::_on_body_entered(Node *body) {
    if (body != nullptr && body->is_in_group("Player")) {
        player_en_puerta = true;
    }
}

void Puerta::_on_body_exited(Node *body) {
    if (body != nullptr && body->is_in_group("Player")) {
        player_en_puerta = false;
    }
}

void Puerta::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (!player_en_puerta || ya_activada) {
        return;
    }

    Input *input = Input::get_singleton();
    // Cambia "interact" por el nombre de tu acción en Mapa de Entrada (p. ej. "ui_accept")
    if (input != nullptr && input->is_action_just_pressed("interact")) {
          UtilityFunctions::print("tecla presionada, cambiando mapa...");
        ya_activada = true;
         Node *raiz = get_tree()->get_current_scene();
        if (raiz != nullptr) {
            UtilityFunctions::print("Escena raiz: ", raiz->get_name(), " (", raiz->get_class(), ")");

            Node *gm = raiz->has_method("CambiarMapa") ? raiz : raiz->find_child("GameManager", true, false);
            if (gm != nullptr) {
                UtilityFunctions::print("Nodo hallado: ", gm->get_name(), " | Ruta: ", gm->get_path(), " | Clase: ", gm->get_class());
                if (gm->has_method("CambiarMapa")) {
                    gm->call_deferred("CambiarMapa");
                } else {
                    UtilityFunctions::print("El nodo hallado NO tiene el metodo CambiarMapa");
                }
            } else {
                UtilityFunctions::print("No se encontro ningun nodo GameManager");
            }
}
    }
}