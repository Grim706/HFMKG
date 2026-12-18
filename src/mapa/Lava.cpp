#include "Lava.h"
#include <godot_cpp/classes/engine.hpp>
using namespace godot;


void Lava::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_body_entered", "body"), &Lava::_on_body_entered);
    ClassDB::bind_method(D_METHOD("_on_body_exited", "body"), &Lava::_on_body_exited);
}
void Lava::_ready() {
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

void Lava::_on_body_entered(Node *body) {
    if (body == nullptr || !body->is_in_group("Player") ||
        !body->has_method("damage_player") || !body->has_method("HitLava")) {
        return;
    }

    player = Object::cast_to<Ninja>(body);
    if (player == nullptr) {
        return;
    }

    apply_damage();
    player->call("HitLava",-500);
    tiempo_restante = intervalo_daño;
}

void Lava::_on_body_exited(Node *body) {
    if (body != nullptr && body == player) {
        player = nullptr;
        tiempo_restante = 0.0;
    }
}

void Lava::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint() || player == nullptr) {
        return;
    }

    // Si el jugador sigue dentro de la lava, vuelve a hacer daño cada intervalo_daño segundos
    tiempo_restante -= delta;
    if (tiempo_restante <= 0.0) {
        apply_damage();
        tiempo_restante = intervalo_daño;
    }
}

void Lava::apply_damage() {
    if (player != nullptr && player->has_method("damage_player")) {
        player->call("damage_player", daño, this);
    }
}