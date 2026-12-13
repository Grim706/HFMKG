// ninja.hpp
#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

class Ninja : public CharacterBody2D {
    GDCLASS(Ninja, CharacterBody2D)

public:
    enum State {
        MOVE = 0,
        CLIMB = 1
    };

private:
    State state = MOVE;

    double max_speed = 500.0;
    double acceleration = 5000.0;
    double air_acceleration = 15000.0;
    double friction = 5000.0;
    double air_friction = 2500.0;
    double up_gravity = 2500.0;
    double down_gravity = 2650.0;
    double jump_amount = 1150.0;

    double coyote_time = 0.0;

    Ref<PackedScene> kunai_scene;

    AnimationPlayer *animation_player_upper = nullptr;
    AnimationPlayer *animation_player_lower = nullptr;
    Node2D *anchor = nullptr;
    RayCast2D *ray_cast_upper = nullptr;
    RayCast2D *ray_cast_lower = nullptr;

    void _on_lower_animation_changed(const String &animation_name);
    void _on_upper_animation_finished(const String &animation_name);

    void jump();
    void accelerate_horizontal(double horizontal_direction, double delta);
    void apply_friction(double delta);
    void apply_gravity(double delta);
    bool should_climb() const;

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _physics_process(double delta) override;

    // Getters and setters for @export properties
    void set_state(State p_state);
    State get_state() const;

    void set_max_speed(double p_val);
    double get_max_speed() const;
    void set_acceleration(double p_val);
    double get_acceleration() const;
    void set_air_acceleration(double p_val);
    double get_air_acceleration() const;
    void set_friction(double p_val);
    double get_friction() const;
    void set_air_friction(double p_val);
    double get_air_friction() const;
    void set_up_gravity(double p_val);
    double get_up_gravity() const;
    void set_down_gravity(double p_val);
    double get_down_gravity() const;
    void set_jump_amount(double p_val);
    double get_jump_amount() const;
};

} // namespace godot

VARIANT_ENUM_CAST(Ninja::State);