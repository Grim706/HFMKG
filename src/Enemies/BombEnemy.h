#ifndef BOMB_ENEMY_H
#define BOMB_ENEMY_H

#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>
#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>

namespace godot {

class BombEnemy : public CharacterBody2D {
    GDCLASS(BombEnemy, CharacterBody2D)

private:
    AnimatedSprite2D *anim_sprite = nullptr;
    AudioStreamPlayer2D *explosion_sfx = nullptr;
    Area2D *vision_area = nullptr;
    Area2D *attack_range = nullptr;
    Area2D *explosion_area = nullptr;
    CollisionShape2D *explosion_shape = nullptr;
    CollisionShape2D *body_shape = nullptr;
    RayCast2D *ground_probe = nullptr;
    Node2D *target = nullptr;

    int health = 50;
    int max_health = 50;
    int explosion_damage = 25;
    double move_speed = 150.0;
    double gravity = 980.0;
    double fuse_time = 0.33;
    double fuse_timer = 0.0;
    bool is_exploding = false;
    bool explosion_area_activated = false;
    bool explosion_damage_checked = false;
    bool enemy_collisions_configured = false;

    void start_explosion();
    void apply_explosion_damage();
    void _on_vision_body_entered(Node *body);
    void _on_vision_body_exited(Node *body);
    void _on_attack_range_body_entered(Node *body);
    void _on_animation_finished();

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _physics_process(double delta) override;

    void damage_enemy(int damage, Node2D *source);
    void aplicar_multiplicadores_dificultad(float hp_multiplier, float damage_multiplier);
    void set_damage(int p_damage);
    int get_damage() const;
    void set_fuse_time(double p_time);
    double get_fuse_time() const;
};

}

#endif
