// kunai.hpp
#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/node.hpp>

namespace godot {

class Kunai : public CharacterBody2D {
    GDCLASS(Kunai, CharacterBody2D)

private:
    double speed = 1500.0;
    double vel = 0.0;

protected:
    static void _bind_methods();

public:
    void _physics_process(double delta) override;

    void set_speed(double p_speed);
    double get_speed() const;

    void set_vel(double p_vel);
    double get_vel() const;

    void _on_hitbox_body_entered(Node *body);
    int damage = 20; // ajusta el daño que quieras
    void _ready() override;
};

} // namespace godot