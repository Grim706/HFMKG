#ifndef BANDIDO_H
#define BANDIDO_H

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/marker2d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/shader.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/vector2.hpp>

using namespace godot;

class Bandido : public CharacterBody2D {
    GDCLASS(Bandido, CharacterBody2D)

private:
    double speed = 20.0;
    bool puede_disparar = false;
    Sprite2D *sprite = nullptr;
    Node2D *player = nullptr;
    Marker2D *marker = nullptr;
    AnimatedSprite2D *anim_sprite = nullptr;
    AudioStreamPlayer2D *hurt_sfx = nullptr;
    AudioStreamPlayer2D *fire_sfx = nullptr;
    AudioStreamPlayer2D *death_sfx = nullptr;
    RayCast2D *ground_probe = nullptr;
    Area2D *vision = nullptr;
    double tiempo_disparo = 1.1;
    double cooldown_disparo = 1.5;
    double attack_timer = 0.0;
    double cooldown_disparo_timer = 0.0;
    bool disparo_realizado = false;
    static constexpr double GRAVEDAD = 980.0;
    Ref<PackedScene> proyectil_scene;
    NodePath proyectil_scene_path = NodePath("res://Scenes/Enemies/proyectil.tscn");
    void seguir_jugador();
    bool disparar();

    double flash_duration = 0.12;
    double flash_timer = 0.0;
    Ref<ShaderMaterial> flash_material;

    int health = 100;
    int max_health = 100;
    int damage = 10;
    float projectile_damage_multiplier = 1.0f;
    bool is_hit = false;
    bool is_dead = false;

    bool mirar_derecha = false;
    bool atacando = false;

protected:
    static void _bind_methods();

public:
    Bandido() = default;
    ~Bandido() override = default;

    void _ready() override;
    void _physics_process(double delta) override;

    void set_speed(double p_speed);
    double get_speed() const;
    void set_tiempo_disparo(double p_tiempo);
    double get_tiempo_disparo() const;
    void set_cooldown_disparo(double p_cooldown);
    double get_cooldown_disparo() const;

    void set_proyectil_scene_path(const NodePath &p_path);
    NodePath get_proyectil_scene_path() const;

    void _on_vision_body_entered(Node *body);
    void _on_vision_body_exited(Node *body);

    void _on_animation_finished();
    void trigger_hit_flash(double duration);
    void update_hit_flash(double delta);
    void damage_enemy(int damage, Node2D *source = nullptr);
    void hit_enemy(Node2D *source = nullptr);
    void aplicar_multiplicadores_dificultad(float hp_multiplier, float damage_multiplier);
    void set_damage(int p_damage);
    int get_damage() const;

};

#endif