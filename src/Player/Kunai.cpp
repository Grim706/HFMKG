#include "Kunai.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/variant/callable.hpp>

using namespace godot;

void Kunai::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_direccion", "p_dir"), &Kunai::set_direccion);
    ClassDB::bind_method(D_METHOD("get_direccion"), &Kunai::get_direccion);
    ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "direccion"), "set_direccion", "get_direccion");

    ClassDB::bind_method(D_METHOD("_on_area_entered", "area"), &Kunai::_on_area_entered);
    ClassDB::bind_method(D_METHOD("set_velocidad", "p_vel"), &Kunai::set_velocidad);
    ClassDB::bind_method(D_METHOD("get_velocidad"), &Kunai::get_velocidad);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "velocidad"), "set_velocidad", "get_velocidad");

    ClassDB::bind_method(D_METHOD("set_dano", "p_dano"), &Kunai::set_dano);
    ClassDB::bind_method(D_METHOD("get_dano"), &Kunai::get_dano);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "dano"), "set_dano", "get_dano");

    ClassDB::bind_method(D_METHOD("set_es_del_jugador", "p_es_del_jugador"), &Kunai::set_es_del_jugador);
    ClassDB::bind_method(D_METHOD("get_es_del_jugador"), &Kunai::get_es_del_jugador);
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "es_del_jugador"), "set_es_del_jugador", "get_es_del_jugador");

    ClassDB::bind_method(D_METHOD("_on_body_entered", "body"), &Kunai::_on_body_entered);
}

void Kunai::aplicar_orientacion() {
    if (anim == nullptr) {
        return;
    }

    if (direccion.x < 0.0) {
        anim->set_flip_h(true);
    } else if (direccion.x > 0.0) {
        anim->set_flip_h(false);
    }
    orientacion_aplicada = true;
}

void Kunai::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    Callable area_cb(this, "_on_area_entered");
    if (!is_connected("area_entered", area_cb)) {
        connect("area_entered", area_cb);
    }
    if (has_node(NodePath("AnimatedSprite2D"))) {
        anim = get_node<AnimatedSprite2D>(NodePath("AnimatedSprite2D"));
        if (anim != nullptr && anim->get_sprite_frames().is_valid()) {
            if (anim->get_sprite_frames()->has_animation("default")) {
                anim->play("default");
            } else {
                anim->play();
            }
        }
    }
    
    aplicar_orientacion();

    Callable body_cb(this, "_on_body_entered");
    if (!is_connected("body_entered", body_cb)) {
        connect("body_entered", body_cb);
    }
}

void Kunai::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (!orientacion_aplicada && anim != nullptr) {
        aplicar_orientacion();
    }

    Vector2 dir_segura = direccion;
    if (dir_segura.length_squared() > 0.0) {
        dir_segura = dir_segura.normalized();
    } else {
        dir_segura = Vector2(1.0, 0.0);
    }

    Vector2 pos = get_position();
    pos += dir_segura * velocidad * delta;
    set_position(pos);

    tiempo_transcurrido += delta;
    if (tiempo_transcurrido >= tiempo_vida) {
       queue_free();
    }
}

void Kunai::set_direccion(const Vector2 &p_dir) {
    direccion = p_dir;
    orientacion_aplicada = false;
    aplicar_orientacion();
}

Vector2 Kunai::get_direccion() const {
    return direccion;
}

void Kunai::set_velocidad(double p_vel) {
    velocidad = p_vel;
}

double Kunai::get_velocidad() const {
    return velocidad;
}

void Kunai::set_dano(int p_dano) {
    dano = p_dano;
}

int Kunai::get_dano() const {
    return dano;
}

void Kunai::set_es_del_jugador(bool p_es_del_jugador) {
    es_del_jugador = p_es_del_jugador;
}

bool Kunai::get_es_del_jugador() const {
    return es_del_jugador;
}

void Kunai::_on_body_entered(Node *body) {
    if (body == nullptr || impacto_procesado) {
        return;
    }

    if (body->is_in_group("enemy")) {
        if (es_del_jugador && body->has_method("damage_enemy")) {
            body->call("damage_enemy", dano, this);
            impacto_procesado = true;
            queue_free();
        }
        return;
    }

    impacto_procesado = true;
    queue_free();
}

void Kunai::_on_area_entered(Area2D *area) {
    if (area == nullptr || impacto_procesado) {
        return;
    }

    Node *parent = area->get_parent();
    if (parent == nullptr) {
        return;
    }
    if (es_del_jugador && parent->is_in_group("enemy")) {
        if (parent->has_method("damage_enemy")) {
            parent->call("damage_enemy", dano, this);
            impacto_procesado = true;
            queue_free();
        }
    }
}