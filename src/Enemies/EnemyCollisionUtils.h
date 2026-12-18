#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/kinematic_collision2d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>
#include <godot_cpp/classes/shape2d.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/memory.hpp>
#include <godot_cpp/variant/rect2.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <cmath>

namespace godot {
inline RayCast2D *create_ground_probe(CharacterBody2D *body) {
    if (body == nullptr) {
        return nullptr;
    }

    RayCast2D *probe = memnew(RayCast2D);
    probe->set_name("GroundProbe");
    probe->set_collision_mask(body->get_collision_mask());
    probe->set_collide_with_areas(false);
    probe->set_collide_with_bodies(true);
    probe->set_exclude_parent_body(true);
    probe->set_target_position(Vector2(0.0, 24.0));
    body->add_child(probe);
    return probe;
}

inline bool has_ground_ahead(CharacterBody2D *body, RayCast2D *probe, double direction) {
    if (body == nullptr || probe == nullptr) {
        return false;
    }

    double probe_x = direction >= 0.0 ? 18.0 : -18.0;
    double center_x = 0.0;
    double probe_y = 8.0;
    CollisionShape2D *collision_shape = Object::cast_to<CollisionShape2D>(
        body->get_node_or_null(NodePath("CollisionShape2D"))
    );
    if (collision_shape != nullptr) {
        Ref<Shape2D> shape = collision_shape->get_shape();
        if (shape.is_valid()) {
            const Rect2 bounds = shape->get_rect();
            const Vector2 shape_scale = collision_shape->get_scale();
            const Vector2 half_size(
                bounds.get_size().x * std::abs(shape_scale.x) * 0.5,
                bounds.get_size().y * std::abs(shape_scale.y) * 0.5
            );
            const Vector2 center = collision_shape->get_position() +
                (bounds.get_position() + bounds.get_size() * 0.5) * shape_scale;
            center_x = center.x;
            probe_x = center.x + (direction >= 0.0 ? half_size.x + 2.0 : -half_size.x - 2.0);
            probe_y = center.y + half_size.y - 2.0;
        }
    }

    probe->set_position(Vector2(center_x, probe_y));
    probe->force_raycast_update();
    if (!probe->is_colliding()) {
        return true;
    }

    probe->set_position(Vector2(probe_x, probe_y));
    probe->force_raycast_update();
    return probe->is_colliding();
}

inline double get_patrol_direction_away_from_wall(CharacterBody2D *body) {
    if (body == nullptr || !body->is_on_wall()) {
        return 0.0;
    }

    for (int i = 0; i < body->get_slide_collision_count(); ++i) {
        Ref<KinematicCollision2D> collision = body->get_slide_collision(i);
        if (!collision.is_valid()) {
            continue;
        }

        Node *collider = Object::cast_to<Node>(collision->get_collider());
        if (collider != nullptr && collider->is_in_group("enemy")) {
            continue;
        }

        const Vector2 normal = collision->get_normal();
        if (std::abs(normal.x) > 0.2) {
            return normal.x > 0.0 ? 1.0 : -1.0;
        }
    }

    return 0.0;
}

inline void ignore_enemy_body_collisions(CharacterBody2D *body) {
    if (body == nullptr || !body->is_inside_tree()) {
        return;
    }

    SceneTree *tree = body->get_tree();
    if (tree == nullptr) {
        return;
    }

    TypedArray<Node> enemies = tree->get_nodes_in_group("enemy");
    for (int i = 0; i < enemies.size(); ++i) {
        Node *node = Object::cast_to<Node>(enemies[i]);
        CharacterBody2D *enemy = Object::cast_to<CharacterBody2D>(node);
        if (enemy == nullptr || enemy == body) {
            continue;
        }

        body->add_collision_exception_with(enemy);
        enemy->add_collision_exception_with(body);
    }
}

}
