// En Cofre.cpp
#include "Cofre.h"
#include "GameManager.h"

#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/random_number_generator.hpp>
#include <godot_cpp/classes/rigid_body2d.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/scene_tree_timer.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void Cofre::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_item_scene", "p_scene"), &Cofre::set_item_scene);
    ClassDB::bind_method(D_METHOD("get_item_scene"), &Cofre::get_item_scene);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "item_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"),
                 "set_item_scene", "get_item_scene");
    ClassDB::bind_method(D_METHOD("interact"), &Cofre::interact);
    ClassDB::bind_method(D_METHOD("set_launch_impulse", "p_impulse"), &Cofre::set_launch_impulse);
    ClassDB::bind_method(D_METHOD("get_launch_impulse"), &Cofre::get_launch_impulse);
    ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "launch_impulse"), "set_launch_impulse", "get_launch_impulse");

    ClassDB::bind_method(D_METHOD("_on_body_entered", "p_body"), &Cofre::_on_body_entered);
    ClassDB::bind_method(D_METHOD("_on_body_exited", "p_body"), &Cofre::_on_body_exited);
    ClassDB::bind_method(D_METHOD("open_chest"), &Cofre::open_chest);
    ClassDB::bind_method(D_METHOD("stop_open_sfx"), &Cofre::stop_open_sfx);
}

void Cofre::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Area2D *area = Object::cast_to<Area2D>(find_child("Area2D", true, false));
    open_sfx = Object::cast_to<AudioStreamPlayer2D>(find_child("Open sfx", true, false));
    if (area != nullptr) {
        area->connect("body_entered", Callable(this, "_on_body_entered"));
        area->connect("body_exited", Callable(this, "_on_body_exited"));
    }

    // En _ready()

}

void Cofre::_on_body_entered(Node2D *p_body) {
    if (p_body != nullptr && p_body->get_name() == StringName("Player")) {
        player_in_range = true;
    }
}

void Cofre::_on_body_exited(Node2D *p_body) {
    if (p_body != nullptr && p_body->get_name() == StringName("Player")) {
        player_in_range = false;
    }
}

void Cofre::_unhandled_input(const Ref<InputEvent> &p_event) {
    if (Engine::get_singleton()->is_editor_hint() || !p_event.is_valid()) {
        return;
    }

    // Cambia "interact" por la acción que tengas en Mapa de Entrada (p. ej. "ui_accept" o tecla E)
    if (!is_opened && player_in_range && p_event->is_action_pressed("interact")) {
        open_chest();
        get_viewport()->set_input_as_handled();
    }
}

void Cofre::open_chest() {
    if (is_opened) {
        return;
    }
    is_opened = true;

    if (open_sfx != nullptr) {
        open_sfx->play(6.0);
        SceneTree *scene_tree = get_tree();
        if (scene_tree != nullptr) {
            Ref<SceneTreeTimer> timer = scene_tree->create_timer(0.8);
            timer->connect("timeout", Callable(this, "stop_open_sfx"));
        }
    }

    AnimatedSprite2D *sprite = Object::cast_to<AnimatedSprite2D>(find_child("AnimatedSprite2D", true, false));
    if (sprite != nullptr) {
        Ref<SpriteFrames> frames = sprite->get_sprite_frames();
        if (frames.is_valid() && frames->has_animation("Open")) {
            sprite->play("Open");
        }
    }

    Ref<PackedScene> reward_scene = item_scene;
    SceneTree *tree = get_tree();
    Node *current_scene = tree != nullptr ? tree->get_current_scene() : nullptr;
    GameManager *game_manager = Object::cast_to<GameManager>(current_scene);
    if (game_manager == nullptr && current_scene != nullptr) {
        game_manager = Object::cast_to<GameManager>(
            current_scene->find_child("GameManager", true, false)
        );
    }

    const char *scene_path = nullptr;
    if (game_manager != nullptr) {
        switch (game_manager->sortear_recompensa_cofre()) {
            case GameManager::LootType::HEALTH_POTION:
                scene_path = "res://Scenes/Objects/HealthPotion.tscn";
                break;
            case GameManager::LootType::SPEED_POTION:
                scene_path = "res://Scenes/Objects/speed_potion.tscn";
                break;
            case GameManager::LootType::INVINCIBILITY_POTION:
                scene_path = "res://Scenes/Objects/invincibility_potion.tscn";
                break;
            case GameManager::LootType::KUNAI_AMMO:
                scene_path = "res://Scenes/Objects/kunai_ammo.tscn";
                break;
            case GameManager::LootType::NOTHING:
                return;
            default:
                UtilityFunctions::push_error("El cofre recibió un tipo de recompensa desconocido.");
                return;
        }
    } else if (!reward_scene.is_valid()) {
        Ref<RandomNumberGenerator> rng;
        rng.instantiate();
        rng->randomize();

        int roll = rng->randi_range(0, 92);
        if (roll < 20) {
            scene_path = "res://Scenes/Objects/HealthPotion.tscn";
        } else if (roll < 38) {
            scene_path = "res://Scenes/Objects/speed_potion.tscn";
        } else if (roll < 53) {
            scene_path = "res://Scenes/Objects/invincibility_potion.tscn";
        } else if (roll < 63) {
            scene_path = "res://Scenes/Objects/kunai_ammo.tscn";
        } else {
            return;
        }
    }

    if (scene_path != nullptr) {
        reward_scene = ResourceLoader::get_singleton()->load(scene_path);
        if (!reward_scene.is_valid()) {
            UtilityFunctions::push_error(
                String("No se pudo cargar la recompensa del cofre: ") + scene_path
            );
            return;
        }
    }

    if (!reward_scene.is_valid()) {
        UtilityFunctions::push_warning("Cofre: item_scene no asignado");
        return;
    }

    Node *parent_target = (get_tree() != nullptr && get_tree()->get_current_scene() != nullptr)
                              ? get_tree()->get_current_scene()
                              : get_parent();
    if (parent_target == nullptr) {
        return;
    }

    Node2D *spawn_node = Object::cast_to<Node2D>(find_child("SpawnPoint", true, false));
    Vector2 spawn_pos = (spawn_node != nullptr) ? spawn_node->get_global_position()
                                                  : (get_global_position() + Vector2(16.0f, -8.0f));

    Node *inst = reward_scene->instantiate();
    Node2D *item_2d = Object::cast_to<Node2D>(inst);
    if (item_2d == nullptr) {
        if (inst != nullptr) {
            inst->queue_free();
        }
        return;
    }

    parent_target->add_child(item_2d);
    item_2d->set_global_position(spawn_pos);

    RigidBody2D *rb = Object::cast_to<RigidBody2D>(item_2d);
    if (rb != nullptr) {
        rb->apply_central_impulse(launch_impulse);
    }
}
void Cofre::interact() {
    if (!is_opened) {
        open_chest();
    }
}

void Cofre::stop_open_sfx() {
    if (open_sfx != nullptr) {
        open_sfx->stop();
    }
}

void Cofre::set_item_scene(const Ref<PackedScene> &p_scene) { item_scene = p_scene; }
Ref<PackedScene> Cofre::get_item_scene() const { return item_scene; }
void Cofre::set_launch_impulse(const Vector2 &p_impulse) { launch_impulse = p_impulse; }
Vector2 Cofre::get_launch_impulse() const { return launch_impulse; }