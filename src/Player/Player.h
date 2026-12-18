#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/classes/node.hpp>
#include "item_data.h"
#include <godot_cpp/classes/audio_stream_player2d.hpp>
namespace godot {

class Player : public CharacterBody2D {
    GDCLASS(Player, CharacterBody2D);

private:
    double speed = 200.0;
    double speed_multiplier = 1.0;
    double speed_boost_remaining = 0.0;
    double invincibility_remaining = 0.0;
    double jump_velocity = -400.0;
    const double tiempo_lanzamiento_kunai = 0.25;
    int health = 100;
    bool atackar = false;
    bool lanzando_kunai = false;
    bool kunai_lanzado = false;
    bool is_dead = false;
    double tiempo_lanzamiento = 0.0;
    Area2D *hurtbox = nullptr;
    AnimatedSprite2D *anim_sprite = nullptr;
    TextureProgressBar *health_bar = nullptr;
    NodePath health_bar_path = NodePath("CanvasLayer/BarraVida");
    CollisionShape2D *area_collision = nullptr;
    Area2D *area_2d = nullptr;
    Area2D *interact_area = nullptr;
    Ref<PackedScene> proyectil_scene;
    NodePath proyectil_scene_path = NodePath("res://Scenes/Player/Kunai.tscn");
    bool hitPlayer = false;
     Vector2 velocity = Vector2(0, 0);
    Node *current_interactable = nullptr;
     int score = 0;
//AnimatedSprite2D* animated_sprite = nullptr;


    // --- AudioStreamPlayer2D references for sound effects ---
    AudioStreamPlayer2D *slash_sfx = nullptr;
    AudioStreamPlayer2D *jump_sfx = nullptr;
    AudioStreamPlayer2D *kunai_sfx = nullptr;
    AudioStreamPlayer2D *hurt_sfx = nullptr;

protected:
    static void _bind_methods();

public:
    static constexpr int MAX_HEALTH = 100;

    Player();
    ~Player();
    void _ready() override; // 3. Añade _ready para buscar el nodo
    void _physics_process(double delta) override;
    void damage_player(int damage, Node2D *source = nullptr);
    void set_proyectil_scene_path(const NodePath &p_path);
    NodePath get_proyectil_scene_path() const;
    void lanzar_proyectil();
    void _on_hurtbox_area_entered(Area2D *area);
    void set_health(int p_health);
    int get_health() const;
    bool curar(int p_amount);
    bool aplicar_aumento_velocidad(double p_bonus, double p_duration);
    bool aplicar_invencibilidad(double p_duration);
    void _on_item_used(const Ref<ItemData> &p_item);
    void set_health_bar_path(const NodePath &p_path);
    NodePath get_health_bar_path() const;
    void actualizar_barra_vida();
    void _on_area_2d_body_entered(Node *body);
    bool _on_animation_finished();
    void evaluar_cuerpo_golpe(Node *body);
    void HitPlayer(Node2D *source = nullptr);
    void add_score(int amount);
    int get_score() const { return score; }
    void AjustarCamara();
    void Game_Over();
    void HitLava(double impulso_y = -300.0);
    void _on_interact_area_entered(Area2D *p_area);
    void _on_interact_area_exited(Area2D *p_area);
    void _unhandled_input(const Ref<InputEvent> &p_event) override;
};

}