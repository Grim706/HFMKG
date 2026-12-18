// ninja.hpp
#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/shader.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "Items/item_data.h"
#include <godot_cpp/classes/audio_stream_player2d.hpp>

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

    double max_speed = 200.0;
    double acceleration = 5000.0;
    double air_acceleration = 15000.0;
    double friction = 5000.0;
    double air_friction = 2500.0;
    double up_gravity = 980.0;
    double down_gravity = 980.0;
    double jump_amount = 400.0;

    double coyote_time = 0.0;
    int health = 100;
    bool is_dead = false;
    bool is_attacking = false;
    bool is_throwing = false;
    bool kunai_thrown = false;
    bool is_hit = false;
    int attacks_since_cooldown = 0;
    double attack_cooldown_remaining = 0.0;
    static constexpr int ATTACKS_PER_COOLDOWN = 3;
    static constexpr double ATTACK_COOLDOWN_DURATION = 1.0;
    double throw_time = 0.0;
    double speed_multiplier = 1.0;
    double speed_boost_remaining = 0.0;
    double invincibility_remaining = 0.0;
    double hit_flash_timer = 0.0;
    double item_pickup_notice_remaining = 0.0;
    int kunai_count = 5;
    static constexpr int MAX_KUNAI_COUNT = 10;
    static constexpr double ITEM_PICKUP_NOTICE_DURATION = 2.5;
    int score = 0;

    Ref<PackedScene> kunai_scene;
    NodePath kunai_scene_path = NodePath("res://Scenes/Player/Kunai.tscn");
    NodePath health_bar_path = NodePath("CanvasLayer/BarraVida");

    // --- AudioStreamPlayer2D references for sound effects ---
    AudioStreamPlayer2D *slash_sfx = nullptr;
    AudioStreamPlayer2D *jump_sfx = nullptr;
    AudioStreamPlayer2D *kunai_sfx = nullptr;
    AudioStreamPlayer2D *hurt_sfx = nullptr;


    AnimationPlayer *animation_player_upper = nullptr;
    AnimationPlayer *animation_player_lower = nullptr;
    Node2D *anchor = nullptr;
    Sprite2D *sprite_upper = nullptr;
    Sprite2D *sprite_lower = nullptr;
    Ref<ShaderMaterial> hit_flash_material;
    Label *kunai_count_label = nullptr;
    Label *item_pickup_label = nullptr;
    RayCast2D *ray_cast_upper = nullptr;
    RayCast2D *ray_cast_lower = nullptr;
    Area2D *hurtbox = nullptr;
    Area2D *attack_area = nullptr;
    CollisionShape2D *attack_collision = nullptr;
    Area2D *interact_area = nullptr;
    TextureProgressBar *health_bar = nullptr;
    Node *current_interactable = nullptr;

    void _on_lower_animation_changed(const String &animation_name);
    void _on_upper_animation_finished(const String &animation_name);

    void jump();
    void set_facing(double direction);
    void accelerate_horizontal(double horizontal_direction, double delta);
    void apply_friction(double delta);
    void apply_gravity(double delta);
    bool should_climb() const;
    void launch_kunai();
    void update_health_bar();
    void evaluate_attack_body(Node *body);
    double get_knockback_direction(Node2D *source) const;
    void trigger_hit_flash(double duration);
    void update_hit_flash(double delta);
    void update_item_pickup_notice(double delta);
    void update_potion_visual_effect();
    void update_kunai_count_label();
    void game_over();


protected:
    static void _bind_methods();

public:
    static constexpr int MAX_HEALTH = 100;

    void _ready() override;
    void _physics_process(double delta) override;
    void _on_hurtbox_area_entered(Area2D *area);
    void _on_attack_body_entered(Node *body);
    void _on_interact_area_entered(Area2D *area);
    void _on_interact_area_exited(Area2D *area);
    void _on_item_used(const Ref<ItemData> &item);
    void show_item_pickup(const Ref<ItemData> &item, int amount);
    void damage_player(int damage, Node2D *source = nullptr);
    bool heal(int amount);
    bool apply_speed_boost(double bonus, double duration);
    bool aplicar_invencibilidad(double duration);
    int add_kunai_ammo(int amount);
    int get_kunai_count() const;
    void HitPlayer(Node2D *source = nullptr);
    void hit_lava(double impulse_y = -300.0);
    void add_score(int amount);
    int get_score() const;
    void set_health(int health);
    int get_health() const;
    void set_health_bar_path(const NodePath &path);
    NodePath get_health_bar_path() const;
    void set_kunai_scene_path();
    NodePath get_kunai_scene_path() const;
    void adjust_camera();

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