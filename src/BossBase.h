#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <deque.hpp>

namespace godot {

class BossBase : public CharacterBody2D {
    GDCLASS(BossBase, CharacterBody2D);

public:
    enum State {
        STATE_IDLE = 0,
        STATE_CHASE,
        STATE_ATTACK,
        STATE_HURT,
        STATE_DEAD
    };

private:
    int current_state = STATE_IDLE;
    double move_speed = 120.0;
    double gravity = 980.0;
    double attack_range = 64.0;
    double attack_cooldown = 1.0;
    double attack_timer = 0.0;
    int max_hp = 100;
    int hp = 100;
    int attack_damage = 15;
    bool has_hit_this_attack = false;

    Designar::DynDeque<int> attack_queue;
    Node2D *target = nullptr;
    AnimatedSprite2D *anim_sprite = nullptr;
    Area2D *detection_area = nullptr;
    Area2D *attack_area = nullptr;

    void set_state(int new_state);
    void update_idle(double delta);
    void update_chase(double delta);
    void update_attack(double delta);
    void update_hurt(double delta);
    void update_dead(double delta);
    void apply_attack_damage_to_overlapping();
    void _on_detection_body_entered(Node *body);
    void _on_detection_body_exited(Node *body);

protected:
    static void _bind_methods();

public:
    BossBase();
    ~BossBase() override;

    void _ready() override;
    void _physics_process(double delta) override;

    void take_damage(int amount);
    void set_move_speed(double p_speed);
    double get_move_speed() const;
    void set_gravity(double p_gravity);
    double get_gravity() const;
    void set_attack_range(double p_range);
    double get_attack_range() const;
    void set_max_hp(int p_hp);
    int get_max_hp() const;
};

} // namespace godot