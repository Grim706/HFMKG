#include "BombEnemy.h"

#include <algorithm>
#include <cmath>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "EnemyCollisionUtils.h"

using namespace godot;

void BombEnemy::_bind_methods() {
    ClassDB::bind_method(D_METHOD("damage_enemy", "damage", "source"), &BombEnemy::damage_enemy);
    ClassDB::bind_method(
        D_METHOD("aplicar_multiplicadores_dificultad", "hp_multiplier", "damage_multiplier"),
        &BombEnemy::aplicar_multiplicadores_dificultad
    );
    ClassDB::bind_method(D_METHOD("set_damage", "p_damage"), &BombEnemy::set_damage);
    ClassDB::bind_method(D_METHOD("get_damage"), &BombEnemy::get_damage);
    ClassDB::bind_method(D_METHOD("set_fuse_time", "p_time"), &BombEnemy::set_fuse_time);
    ClassDB::bind_method(D_METHOD("get_fuse_time"), &BombEnemy::get_fuse_time);
    ClassDB::bind_method(D_METHOD("_on_vision_body_entered", "body"), &BombEnemy::_on_vision_body_entered);
    ClassDB::bind_method(D_METHOD("_on_vision_body_exited", "body"), &BombEnemy::_on_vision_body_exited);
    ClassDB::bind_method(
        D_METHOD("_on_attack_range_body_entered", "body"),
        &BombEnemy::_on_attack_range_body_entered
    );
    ClassDB::bind_method(D_METHOD("_on_animation_finished"), &BombEnemy::_on_animation_finished);

    ADD_PROPERTY(PropertyInfo(Variant::INT, "damage"), "set_damage", "get_damage");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "fuse_time"), "set_fuse_time", "get_fuse_time");
}

void BombEnemy::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    add_to_group("enemy");
    anim_sprite = Object::cast_to<AnimatedSprite2D>(get_node_or_null("AnimatedSprite2D"));
    explosion_sfx = Object::cast_to<AudioStreamPlayer2D>(get_node_or_null("Explosion sfx"));
    vision_area = Object::cast_to<Area2D>(get_node_or_null("VisionArea"));
    attack_range = Object::cast_to<Area2D>(get_node_or_null("AttackRange"));
    explosion_area = Object::cast_to<Area2D>(get_node_or_null("ExplosionArea"));
    explosion_shape = Object::cast_to<CollisionShape2D>(
        get_node_or_null("ExplosionArea/CollisionShape2D")
    );
    body_shape = Object::cast_to<CollisionShape2D>(get_node_or_null("CollisionShape2D"));
    ground_probe = create_ground_probe(this);

    if (anim_sprite == nullptr || vision_area == nullptr || attack_range == nullptr ||
        explosion_area == nullptr || explosion_shape == nullptr || body_shape == nullptr) {
        UtilityFunctions::push_error(
            "BombEnemy necesita AnimatedSprite2D, VisionArea, AttackRange, ExplosionArea, "
            "ExplosionArea/CollisionShape2D y CollisionShape2D."
        );
        set_physics_process(false);
        return;
    }

    explosion_shape->set_deferred("disabled", true);
    explosion_area->set_deferred("monitoring", false);

    Callable vision_entered(this, "_on_vision_body_entered");
    Callable vision_exited(this, "_on_vision_body_exited");
    Callable attack_entered(this, "_on_attack_range_body_entered");
    Callable animation_finished(this, "_on_animation_finished");

    if (!vision_area->is_connected("body_entered", vision_entered)) {
        vision_area->connect("body_entered", vision_entered);
    }
    if (!vision_area->is_connected("body_exited", vision_exited)) {
        vision_area->connect("body_exited", vision_exited);
    }
    if (!attack_range->is_connected("body_entered", attack_entered)) {
        attack_range->connect("body_entered", attack_entered);
    }
    if (!anim_sprite->is_connected("animation_finished", animation_finished)) {
        anim_sprite->connect("animation_finished", animation_finished);
    }

    anim_sprite->play("idle");
}

void BombEnemy::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (!enemy_collisions_configured) {
        ignore_enemy_body_collisions(this);
        enemy_collisions_configured = true;
    }

    if (is_exploding) {
        if (!explosion_area_activated) {
            fuse_timer += delta;
            if (fuse_timer >= fuse_time && explosion_area != nullptr) {
                explosion_area_activated = true;
                if (explosion_shape != nullptr) {
                    explosion_shape->set_deferred("disabled", false);
                }
                explosion_area->set_deferred("monitoring", true);
            }
            return;
        }

        if (!explosion_damage_checked) {
            apply_explosion_damage();
            explosion_damage_checked = true;
            if (explosion_area != nullptr) {
                explosion_area->set_deferred("monitoring", false);
            }
            if (explosion_shape != nullptr) {
                explosion_shape->set_deferred("disabled", true);
            }
        }
        return;
    }

    if (target == nullptr && vision_area != nullptr) {
        TypedArray<Node2D> visible_bodies = vision_area->get_overlapping_bodies();
        for (int i = 0; i < visible_bodies.size(); ++i) {
            Node2D *body = Object::cast_to<Node2D>(visible_bodies[i]);
            if (body != nullptr && body->is_in_group("Player")) {
                target = body;
                break;
            }
        }
    }

    if (attack_range != nullptr) {
        TypedArray<Node2D> attack_bodies = attack_range->get_overlapping_bodies();
        for (int i = 0; i < attack_bodies.size(); ++i) {
            Node *body = Object::cast_to<Node>(attack_bodies[i]);
            if (body != nullptr && body->is_in_group("Player")) {
                start_explosion();
                return;
            }
        }
    }

    Vector2 velocity = get_velocity();
    if (!is_on_floor()) {
        velocity.y += gravity * delta;
    } else if (velocity.y > 0.0) {
        velocity.y = 0.0;
    }
    if (target != nullptr) {
        const double difference_x = target->get_global_position().x - get_global_position().x;
        if (std::abs(difference_x) > 2.0) {
            velocity.x = difference_x > 0.0 ? move_speed : -move_speed;
            anim_sprite->set_flip_h(difference_x < 0.0);
            if (anim_sprite->get_animation() != StringName("walk")) {
                anim_sprite->play("walk");
            }
        } else {
            velocity.x = 0.0;
            if (anim_sprite->get_animation() != StringName("idle")) {
                anim_sprite->play("idle");
            }
        }
    } else {
        velocity.x = 0.0;
        if (anim_sprite->get_animation() != StringName("idle")) {
            anim_sprite->play("idle");
        }
    }

    if (std::abs(velocity.x) > 1.0 && !has_ground_ahead(this, ground_probe, velocity.x)) {
        velocity.x = 0.0;
        if (anim_sprite->get_animation() != StringName("idle")) {
            anim_sprite->play("idle");
        }
    }

    set_velocity(velocity);
    move_and_slide();
}

void BombEnemy::_on_vision_body_entered(Node *body) {
    if (!is_exploding && body != nullptr && body->is_in_group("Player")) {
        target = Object::cast_to<Node2D>(body);
    }
}

void BombEnemy::_on_vision_body_exited(Node *body) {
    if (body == target) {
        target = nullptr;
    }
}

void BombEnemy::_on_attack_range_body_entered(Node *body) {
    if (body != nullptr && body->is_in_group("Player")) {
        start_explosion();
    }
}

void BombEnemy::start_explosion() {
    if (is_exploding) {
        return;
    }

    is_exploding = true;
    target = nullptr;
    fuse_timer = 0.0;
    explosion_area_activated = false;
    explosion_damage_checked = false;
    set_velocity(Vector2(0.0, 0.0));

    if (body_shape != nullptr) {
        body_shape->set_deferred("disabled", true);
    }
    if (vision_area != nullptr) {
        vision_area->set_deferred("monitoring", false);
    }
    if (attack_range != nullptr) {
        attack_range->set_deferred("monitoring", false);
    }
    if (explosion_area != nullptr) {
        explosion_area->set_deferred("monitoring", false);
    }
    if (explosion_shape != nullptr) {
        explosion_shape->set_deferred("disabled", true);
    }

    if (anim_sprite != nullptr) {
        anim_sprite->play("explode");
        if (explosion_sfx != nullptr) {
            explosion_sfx->play();
        }
    } else {
        queue_free();
    }
}

void BombEnemy::apply_explosion_damage() {
    if (explosion_area == nullptr) {
        return;
    }

    TypedArray<Node2D> bodies = explosion_area->get_overlapping_bodies();
    for (int i = 0; i < bodies.size(); ++i) {
        Node2D *body = Object::cast_to<Node2D>(bodies[i]);
        if (body != nullptr && body->is_in_group("Player") && body->has_method("damage_player")) {
            body->call("damage_player", explosion_damage, this);
            body->call("HitPlayer", explosion_damage);
        }
    }
}

void BombEnemy::_on_animation_finished() {
    if (is_exploding && anim_sprite != nullptr &&
        anim_sprite->get_animation() == StringName("explode")) {
        queue_free();
    }
}

void BombEnemy::damage_enemy(int damage, Node2D *source) {
    if (is_exploding || damage <= 0) {
        return;
    }

    health -= damage;
    if (health > 0) {
        return;
    }

    health = 0;
    if (get_tree() != nullptr && get_tree()->get_current_scene() != nullptr) {
        Node *player = get_tree()->get_current_scene()->find_child("Player", true, false);
        if (player != nullptr && player->has_method("add_score")) {
            player->call("add_score", 100);
        }
    } else if (source != nullptr && source->is_in_group("Player") && source->has_method("add_score")) {
        source->call("add_score", 100);
    }

    start_explosion();
}

void BombEnemy::aplicar_multiplicadores_dificultad(float hp_multiplier, float damage_multiplier) {
    if (is_exploding) {
        return;
    }

    const float health_ratio = max_health > 0
        ? static_cast<float>(health) / static_cast<float>(max_health)
        : 1.0f;
    max_health = std::min(
        500,
        std::max(1, static_cast<int>(std::round(50.0f * std::max(0.1f, hp_multiplier))))
    );
    health = std::max(1, std::min(max_health, static_cast<int>(std::round(max_health * health_ratio))));
    explosion_damage = std::max(
        1,
        std::min(
            100,
            static_cast<int>(std::round(25.0f * std::max(0.1f, damage_multiplier)))
        )
    );
}

void BombEnemy::set_damage(int p_damage) {
    explosion_damage = std::max(1, std::min(100, p_damage));
}

int BombEnemy::get_damage() const {
    return explosion_damage;
}

void BombEnemy::set_fuse_time(double p_time) {
    fuse_time = std::max(0.0, p_time);
}

double BombEnemy::get_fuse_time() const {
    return fuse_time;
}
