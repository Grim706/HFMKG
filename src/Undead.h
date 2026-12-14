#ifndef UNDEAD_H
#define UNDEAD_H

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/shader_material.hpp>

namespace godot {

class Undead : public CharacterBody2D {
    GDCLASS(Undead, CharacterBody2D)

private:
  AnimatedSprite2D *anim_sprite = nullptr;
    Area2D *detection_area = nullptr;
    Area2D *hitbox_area = nullptr;
    CollisionShape2D *hitbox_shape = nullptr;
    RayCast2D *ray_right = nullptr;
    RayCast2D *ray_left = nullptr;
    Node *player_node = nullptr; // Referencia al nodo del jugador

   
    
    

    
    // Tiempo de espera entre ataques
    double flash_duration = 0.12; 
    double flash_timer = 0.0;
    Ref<ShaderMaterial> flash_material;

    int health = 100;
    int daño = 10;
    bool is_dead = false;
    bool is_hit = false;
    bool atacando = false;
    bool perseguir = false;
    bool mirar_derecha = false;
    bool player_in_atac_area = false;

    bool hitbox_window_active = false;
    bool hitbox_activated_this_attack = false;
    float attack_elapsed_timer = 0.0f;
    float hitbox_active_timer = 0.0f;
    float attack_cooldown_timer = 0.0f;
    float ATTACK_HITBOX_START_TIME =1.0f;
    float HITBOX_ACTIVE_DURATION = 0.15f;
    float ATTACK_COOLDOWN_DURATION = 0.6f;
    double patrulla_inicio_x = 0.0;
    static constexpr double GRAVEDAD = 600.0;
    static constexpr double PIG_RUN_SPEED = 20.0;
    static constexpr double VEL_PERSEGUIR = 30.0;
    static constexpr double DISTANCIA_PATRULLA = 120.0;

    void detectar(Vector2 &vel);
    void hit_enemy(Node2D *source);
    void start_attack_if_needed();
    void set_facing_dir(double dir_x);

protected:
    static void _bind_methods();

public:
    Undead() = default;

    void _ready() override;
    void _physics_process(double delta) override;

    void damage_enemy(int damage, Node2D *source);
    void _on_atac_body_entered(Node *body);
    void _on_atac_body_exited(Node *body);
    void _on_animation_finished();
    void trigger_hit_flash(double duration);
    void update_hit_flash(double delta);
    
};

} // namespace godot

#endif // PIG_H