#include "BossBase.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/vector2.hpp>

VARIANT_ENUM_CAST(BossBase::State);

namespace godot {

BossBase::BossBase() {
    current_state = STATE_IDLE;
    hp = max_hp;
    attack_timer = 0.0;
    has_hit_this_attack = false;
}

BossBase::~BossBase() {
}

void BossBase::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_state", "new_state"), &BossBase::set_state);
    ClassDB::bind_method(D_METHOD("take_damage", "amount"), &BossBase::take_damage);
    ClassDB::bind_method(D_METHOD("_on_detection_body_entered", "body"), &BossBase::_on_detection_body_entered);
    ClassDB::bind_method(D_METHOD("_on_detection_body_exited", "body"), &BossBase::_on_detection_body_exited);

    ClassDB::bind_method(D_METHOD("set_move_speed", "p_speed"), &BossBase::set_move_speed);
    ClassDB::bind_method(D_METHOD("get_move_speed"), &BossBase::get_move_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "move_speed"), "set_move_speed", "get_move_speed");

    ClassDB::bind_method(D_METHOD("set_gravity", "p_gravity"), &BossBase::set_gravity);
    ClassDB::bind_method(D_METHOD("get_gravity"), &BossBase::get_gravity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "gravity"), "set_gravity", "get_gravity");

    ClassDB::bind_method(D_METHOD("set_attack_range", "p_range"), &BossBase::set_attack_range);
    ClassDB::bind_method(D_METHOD("get_attack_range"), &BossBase::get_attack_range);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "attack_range"), "set_attack_range", "get_attack_range");

    ClassDB::bind_method(D_METHOD("set_max_hp", "p_hp"), &BossBase::set_max_hp);
    ClassDB::bind_method(D_METHOD("get_max_hp"), &BossBase::get_max_hp);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "max_hp"), "set_max_hp", "get_max_hp");

    BIND_ENUM_CONSTANT(STATE_IDLE);
    BIND_ENUM_CONSTANT(STATE_CHASE);
    BIND_ENUM_CONSTANT(STATE_ATTACK);
    BIND_ENUM_CONSTANT(STATE_HURT);
    BIND_ENUM_CONSTANT(STATE_DEAD);
}

void BossBase::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    hp = max_hp;
    anim_sprite = Object::cast_to<AnimatedSprite2D>(get_node_or_null("AnimatedSprite2D"));
    detection_area = Object::cast_to<Area2D>(get_node_or_null("DetectionArea"));
    attack_area = Object::cast_to<Area2D>(get_node_or_null("AttackArea"));

    UtilityFunctions::print("Boss ready -> anim:", anim_sprite != nullptr,
                            " det:", detection_area != nullptr,
                            " atk:", attack_area != nullptr);

    if (detection_area != nullptr) {
        Callable entered_cb(this, "_on_detection_body_entered");
        Callable exited_cb(this, "_on_detection_body_exited");
        if (!detection_area->is_connected("body_entered", entered_cb)) {
            detection_area->connect("body_entered", entered_cb);
        }
        if (!detection_area->is_connected("body_exited", exited_cb)) {
            detection_area->connect("body_exited", exited_cb);
        }
    }

    attack_queue.push_back(1);
    attack_queue.push_back(2);
}

void BossBase::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    switch (current_state) {
        case STATE_IDLE:
            update_idle(delta);
            break;
        case STATE_CHASE:
            update_chase(delta);
            break;
        case STATE_ATTACK:
            update_attack(delta);
            break;
        case STATE_HURT:
            update_hurt(delta);
            break;
        case STATE_DEAD:
            update_dead(delta);
            break;
        default:
            break;
    }
}

void BossBase::set_state(int new_state) {
    if (current_state == new_state) {
        return;
    }
    current_state = new_state;
    UtilityFunctions::print("Boss state -> ", current_state);

    if (current_state == STATE_ATTACK) {
        attack_timer = 0.0;
        has_hit_this_attack = false;
        if (attack_queue.is_empty()) {
            attack_queue.push_back(1);
            attack_queue.push_back(2);
        }
        int next_pattern = attack_queue.pop_front();
        attack_queue.push_back(next_pattern);
    }

    if (anim_sprite != nullptr) {
        Ref<SpriteFrames> frames = anim_sprite->get_sprite_frames();
        if (frames.is_valid()) {
            switch (current_state) {
                case STATE_IDLE:
                    if (frames->has_animation("idle")) {
                        anim_sprite->play("idle");
                    }
                    break;
                case STATE_CHASE:
                    if (frames->has_animation("chase")) {
                        anim_sprite->play("chase");
                    } else if (frames->has_animation("run")) {
                        anim_sprite->play("run");
                    }
                    break;
                case STATE_ATTACK:
                    if (frames->has_animation("attack")) {
                        anim_sprite->play("attack");
                    }
                    break;
                case STATE_HURT:
                    if (frames->has_animation("hurt")) {
                        anim_sprite->play("hurt");
                    }
                    break;
                case STATE_DEAD:
                    if (frames->has_animation("death")) {
                        anim_sprite->play("death");
                    }
                    break;
                default:
                    break;
            }
        }
    }
}

void BossBase::update_idle(double delta) {
    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    } else {
        vel.x = 0.0;
    }
    set_velocity(vel);
    move_and_slide();

    if (target != nullptr) {
        set_state(STATE_CHASE);
    }
}

void BossBase::update_chase(double delta) {
    if (target == nullptr) {
        set_state(STATE_IDLE);
        return;
    }

    Vector2 to_target = target->get_global_position() - get_global_position();
    double dist_x = Math::abs(to_target.x);
    double dir_x = (to_target.x >= 0.0) ? 1.0 : -1.0;

    if (anim_sprite != nullptr && Math::abs(to_target.x) > 4.0) {
        anim_sprite->set_flip_h(dir_x < 0.0);
    }

    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    }

    if (dist_x <= attack_range) {
        vel.x = 0.0;
        set_velocity(vel);
        move_and_slide();
        set_state(STATE_ATTACK);
        return;
    }

    vel.x = dir_x * move_speed;
    set_velocity(vel);
    move_and_slide();
}

void BossBase::update_attack(double delta) {
    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    }
    vel.x = 0.0;
    set_velocity(vel);
    move_and_slide();

    attack_timer += delta;
    if (!has_hit_this_attack && attack_timer >= 0.25) {
        apply_attack_damage_to_overlapping();
        has_hit_this_attack = true;
    }

    if (attack_timer >= attack_cooldown) {
        attack_timer = 0.0;
        if (target != nullptr) {
            set_state(STATE_CHASE);
        } else {
            set_state(STATE_IDLE);
        }
    }
}

void BossBase::update_hurt(double delta) {
    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    }
    vel.x = 0.0;
    set_velocity(vel);
    move_and_slide();

    attack_timer += delta;
    if (attack_timer >= 0.25) {
        attack_timer = 0.0;
        set_state(target != nullptr ? STATE_CHASE : STATE_IDLE);
    }
}

void BossBase::update_dead(double delta) {
    Vector2 vel = get_velocity();
    if (!is_on_floor()) {
        vel.y += gravity * delta;
    }
    vel.x = 0.0;
    set_velocity(vel);
    move_and_slide();
}

void BossBase::apply_attack_damage_to_overlapping() {
    if (attack_area == nullptr) {
        return;
    }
    TypedArray<Node2D> bodies = attack_area->get_overlapping_bodies();
    for (int i = 0; i < bodies.size(); i++) {
        Node2D *body = Object::cast_to<Node2D>(bodies[i]);
        if (body != nullptr && body != this && body->has_method("take_damage")) {
            body->call("take_damage", attack_damage);
        }
    }
}

void BossBase::_on_detection_body_entered(Node *body) {
    UtilityFunctions::print("Detection body_entered: ", body ); body->get_name();  String("null");
    Node2D *body_2d = Object::cast_to<Node2D>(body);
    if (body_2d != nullptr && body_2d != this) {
        target = body_2d;
    }
}

void BossBase::_on_detection_body_exited(Node *body) {
    if (body == target) {
        target = nullptr;
    }
}

void BossBase::take_damage(int amount) {
    if (current_state == STATE_DEAD) {
        return;
    }
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        set_state(STATE_DEAD);
    } else {
        attack_timer = 0.0;
        set_state(STATE_HURT);
    }
}

void BossBase::set_move_speed(double p_speed) {
    move_speed = p_speed;
}

double BossBase::get_move_speed() const {
    return move_speed;
}

void BossBase::set_gravity(double p_gravity) {
    gravity = p_gravity;
}

double BossBase::get_gravity() const {
    return gravity;
}

void BossBase::set_attack_range(double p_range) {
    attack_range = p_range;
}

double BossBase::get_attack_range() const {
    return attack_range;
}

void BossBase::set_max_hp(int p_hp) {
    max_hp = p_hp;
    if (hp > max_hp) {
        hp = max_hp;
    }
}

int BossBase::get_max_hp() const {
    return max_hp;
}

} // namespace godot