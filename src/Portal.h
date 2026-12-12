#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>

namespace godot {

class Portal : public Area2D {
    GDCLASS(Portal, Area2D)

private:
    CollisionShape2D *collision_shape = nullptr;
    AnimatedSprite2D *anim_sprite = nullptr;

    double elapsed = 0.0;
    double activation_delay = 0.8; // Segundos antes de activar el golpe
    double life_time = 2.5;         // Duración total antes de liberar el nodo
    int damage = 15;
    bool hitbox_active = false;
    bool has_damaged_player = false;

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _process(double delta) override;

    void _on_body_entered(Node *body);
    void set_damage(int p_damage);
    int get_damage() const;
    void set_activation_delay(double p_delay);
    double get_activation_delay() const;
    void _on_animation_finished();
};

} // namespace godot