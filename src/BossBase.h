#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <deque.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/shader.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>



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
    enum AttackType {
    ATTACK_NONE = 0,
    ATTACK_MELEE = 1,
    ATTACK_RANGED = 2
    };
private:
    int current_state = STATE_IDLE;
    double move_speed = 120.0;
    double gravity = 980.0;
  //  double attack_range = 64.0;
   // double attack_cooldown = 50.0;
    double attack_timer = 0.0;
    //int max_hp = 100;
    int hp = 100;
    int attack_damage = 15;
    bool has_hit_this_attack = false;
    Area2D *melee_range_area = nullptr;
    Area2D *ranged_range_area = nullptr;
    int current_attack = ATTACK_NONE;
    //double melee_range = 90.0;
   // double ranged_range = 420.0;
    double melee_damage = 20.0; // o int según tu tipo de daño
    double ranged_damage = 15.0;
    double melee_duration = 1.6;
    double ranged_duration = 1.9;
    double melee_hit_time = 0.9;
    double ranged_spawn_time = 0.8;
    double melee_cooldown = 1.5;
    double melee_cooldown_timer = 0.0;
    double ranged_cooldown = 5.0;
    double ranged_cooldown_timer = 0.0;
    void damage_enemy(int damage, Node2D *source);
    bool melee_hitbox_active = false;
    double melee_hitbox_start_time = 0.8;
    double melee_hitbox_end_time = 1.4;
    double flash_duration = 0.12; 
    double flash_timer = 0.0;

    Ref<PackedScene> projectile_scene;
    Ref<ShaderMaterial> flash_material;

     NodePath projectile_scene_path = NodePath("res://Scenes/portal.tscn");

   // Designar::DynDeque<int> attack_queue;
    Node2D *target = nullptr;
    AnimatedSprite2D *anim_sprite = nullptr;
    Area2D *detection_area = nullptr;
    Area2D *attack_area = nullptr;
    CollisionShape2D *melee_hitbox_shape = nullptr;

    void set_state(int new_state);
    void update_idle(double delta);
    void update_chase(double delta);
    void update_attack(double delta);
    void update_hurt(double delta);
    void update_dead(double delta);
    void apply_attack_damage_to_overlapping();
    void _on_detection_body_entered(Node *body);
    void _on_detection_body_exited(Node *body);
    void set_facing_dir(double dir_x);
    void spawn_ranged_attack();
    void set_projectile_scene(const Ref<PackedScene> &p_scene);
    void trigger_hit_flash(double duration);
    void update_hit_flash(double delta);
    void clear_hit_flash();
    Ref<PackedScene> get_projectile_scene() const;
    bool is_body_in_area(Area2D *area, Node2D *body) const;
    void finish_attack();
    
    void apply_gravity_and_move(double delta, double vel_x);

    // BossBase.h (private)
    AudioStreamPlayer2D *sfx_attack = nullptr;
    AudioStreamPlayer2D *sfx_cast = nullptr;
    AudioStreamPlayer2D *sfx_dead = nullptr;
    AudioStreamPlayer2D *sfx_hit = nullptr;

    void play_sfx(AudioStreamPlayer2D *player, float min_pitch = 1.0f, float max_pitch = 1.0f);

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
    void _on_animation_finished();
    //void set_attack_range(double p_range);
//    double get_attack_range() const;
    void set_max_hp(int p_hp);
    int get_max_hp() const;
};

} // namespace godot