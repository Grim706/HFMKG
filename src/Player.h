// Player.h
#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>

namespace godot {

class Player : public CharacterBody2D {
    GDCLASS(Player, CharacterBody2D)

public:
    enum State {
        MOVE = 0,
        CLIMB = 1
    };

private:

    // --- AudioStreamPlayer2D references for sound effects ---
    AudioStreamPlayer2D *slash_sfx = nullptr;
    AudioStreamPlayer2D *jump_sfx = nullptr;
    AudioStreamPlayer2D *kunai_sfx = nullptr;
    AudioStreamPlayer2D *hurt_sfx = nullptr;

    // --- Ninja movement, climbing & dual-AnimationPlayer state ---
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
    String proyectil_scene_path = "res://Scenes/kunai.tscn";

    AnimationPlayer *animation_player_upper = nullptr;
    AnimationPlayer *animation_player_lower = nullptr;
    Node2D *anchor = nullptr;
    RayCast2D *ray_cast_upper = nullptr;
    RayCast2D *ray_cast_lower = nullptr;

    // --- Health, combat, UI & interaction state ---
    int health = 100;
    bool atackar = false;
    int attack_damage = 30;
    bool is_dead = false;
    bool hitPlayer = false;
    int score = 0;

    Area2D *hurtbox = nullptr;
    Area2D *area_2d = nullptr;
    CollisionShape2D *area_collision = nullptr;
    Area2D *interact_area = nullptr;
    Node *current_interactable = nullptr;

    TextureProgressBar *health_bar = nullptr;
    NodePath health_bar_path = NodePath("CanvasLayer/BarraVida");
    double attack_area_base_x = 0.0;

    // --- Internal Ninja helpers ---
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
    Player() = default;
    ~Player() override = default;

    void _ready() override;
    void _physics_process(double delta) override;

    // --- Ninja getters/setters ---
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

    // --- Existing Player public API (kept identical for MapController, enemies, etc.) ---
    void damage_player(int damage, Node2D *source = nullptr);
    void set_proyectil_scene_path(const NodePath &p_path);
    NodePath get_proyectil_scene_path() const;
    void lanzar_proyectil();

    void set_attack_damage(int p_damage);
    int get_attack_damage() const;

    void _on_hurtbox_area_entered(Area2D *area);
    void set_health(int p_health);
    int get_health() const;
    void set_health_bar_path(const NodePath &p_path);
    NodePath get_health_bar_path() const;
    void actualizar_barra_vida();

    void _on_area_2d_body_entered(Node *body);
    void evaluar_cuerpo_golpe(Node *body);

    void HitPlayer(Node2D *source = nullptr);
    void HitLava(double impulso_y = -300.0);

    void add_score(int amount);
    int get_score() const { return score; }

    void AjustarCamara();
    void Game_Over();

    void _on_interact_area_entered(Area2D *p_area);
    void _on_interact_area_exited(Area2D *p_area);
};

} // namespace godot

VARIANT_ENUM_CAST(Player::State);   