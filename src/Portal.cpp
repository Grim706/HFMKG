#include "Portal.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void Portal::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_body_entered", "body"), &Portal::_on_body_entered);

    ClassDB::bind_method(D_METHOD("set_damage", "p_damage"), &Portal::set_damage);
    ClassDB::bind_method(D_METHOD("get_damage"), &Portal::get_damage);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "damage"), "set_damage", "get_damage");

    ClassDB::bind_method(D_METHOD("set_activation_delay", "p_delay"), &Portal::set_activation_delay);
    ClassDB::bind_method(D_METHOD("get_activation_delay"), &Portal::get_activation_delay);
    ClassDB::bind_method(D_METHOD("_on_animation_finished"), &Portal::_on_animation_finished);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "activation_delay"), "set_activation_delay", "get_activation_delay");
}

void Portal::_ready() {
    collision_shape = Object::cast_to<CollisionShape2D>(get_node_or_null("CollisionShape2D"));
    anim_sprite = Object::cast_to<AnimatedSprite2D>(get_node_or_null("AnimatedSprite2D"));

    // Empieza desactivado para dar tiempo de aviso/animación antes del golpe
    if (collision_shape != nullptr) {
        collision_shape->set_deferred("disabled", true);
    }

    Callable cb(this, "_on_body_entered");
    if (!is_connected("body_entered", cb)) {
        connect("body_entered", cb);
    }
    if (anim_sprite != nullptr) {
    Callable anim_finished_cb(this, "_on_animation_finished");
    if (!anim_sprite->is_connected("animation_finished", anim_finished_cb)) {
        anim_sprite->connect("animation_finished", anim_finished_cb);
    }
}
    /*
    if (anim_sprite != nullptr && anim_sprite->get_sprite_frames().is_valid()) {
        if (anim_sprite->get_sprite_frames()->has_animation("default")) {
            anim_sprite->play("default");
        }
    }*/

    set_process(true);
}

void Portal::_process(double delta) {
    elapsed += delta;

    // Activa el CollisionShape2D al cumplirse el retraso configurado
    if (!hitbox_active && elapsed >= activation_delay) {
        hitbox_active = true;
        if (collision_shape != nullptr) {
            collision_shape->set_deferred("disabled", false);
        }

        // Si el jugador ya está dentro al activarse, revisa solapamientos actuales
        TypedArray<Node2D> overlapping = get_overlapping_bodies();
        for (int i = 0; i < overlapping.size(); i++) {
            Node2D *b = Object::cast_to<Node2D>(overlapping[i]);
            if (b != nullptr) {
                _on_body_entered(b);
            }
        }
    }

    if (elapsed >= life_time) {
        queue_free();
    }
}

void Portal::_on_body_entered(Node *body) {
    if (!hitbox_active || has_damaged_player || body == nullptr) {
        return;
    }

    if (body->is_in_group("Player") && body->has_method("damage_player")) {
        body->call("damage_player", damage,this);
        body->call("HitPlayer",damage);
        has_damaged_player = true;
    }
}

void Portal::set_damage(int p_damage) {
    damage = p_damage;
}

int Portal::get_damage() const {
    return damage;
}

void Portal::set_activation_delay(double p_delay) {
    activation_delay = p_delay;
}

double Portal::get_activation_delay() const {
    return activation_delay;
}

void Portal::_on_animation_finished() {
    if (hitbox_active || elapsed >= activation_delay) {
        queue_free();
    }
}