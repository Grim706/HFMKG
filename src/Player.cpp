#include "Player.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <algorithm>

using namespace godot;

void Player::_bind_methods() {
	ClassDB::bind_method(D_METHOD("_on_item_used", "item"), &Player::_on_item_used);
	ClassDB::bind_method(D_METHOD("take_damage", "amount"), &Player::take_damage);
	ClassDB::bind_method(D_METHOD("get_health"), &Player::get_health);
	ClassDB::bind_method(D_METHOD("get_max_health"), &Player::get_max_health);
	ClassDB::bind_method(D_METHOD("is_invincible"), &Player::is_invincible);
}

Player::Player() {
	base_speed = speed;
}

Player::~Player() {}

void Player::_ready() {
	base_speed = speed;
}

void Player::_on_item_used(const Ref<ItemData> &p_item) {
	if (p_item.is_null()) {
		return;
	}

	switch (p_item->get_item_type()) {
		case ItemData::TYPE_HEAL_POTION: {
			// +30% de vida máxima, sin sobrepasar el 100% (max_health)
			double heal = max_health * static_cast<double>(p_item->get_effect_value());
			current_health = std::min(max_health, current_health + heal);
			break;
		}
		case ItemData::TYPE_INVINCIBILITY_POTION: {
			// Inmune a cualquier daño durante 15 segundos (o p_item->get_duration())
			invincibility_timer = static_cast<double>(p_item->get_duration());
			break;
		}
		case ItemData::TYPE_SPEED_POTION: {
			// +30% de rapidez durante 15 segundos
			speed_boost_timer = static_cast<double>(p_item->get_duration());
			speed = base_speed * (1.0 + static_cast<double>(p_item->get_effect_value()));
			break;
		}
		default:
			break;
	}
}

void Player::take_damage(double p_amount) {
	if (invincibility_timer > 0.0 || p_amount <= 0.0) {
		return;
	}
	current_health = std::max(0.0, current_health - p_amount);
}

void Player::_physics_process(double delta) {
	Input *input = Input::get_singleton();

	// Actualizar temporizadores de efectos (15 segundos)
	if (invincibility_timer > 0.0) {
		invincibility_timer = std::max(0.0, invincibility_timer - delta);
	}

	if (speed_boost_timer > 0.0) {
		speed_boost_timer = std::max(0.0, speed_boost_timer - delta);
		if (speed_boost_timer <= 0.0) {
			speed = base_speed;
		}
	}

	// Añadir la gravedad
	if (!is_on_floor()) {
		Vector2 gravity = get_gravity();
		set_velocity(get_velocity() + gravity * delta);
	}

	// Manejar el salto
	if (input->is_action_just_pressed("ui_accept") && is_on_floor()) {
		Vector2 velocity = get_velocity();
		velocity.y = jump_velocity;
		set_velocity(velocity);
	}

	// Obtener la dirección de entrada y manejar movimiento/desaceleración
	double direction = input->get_axis("ui_left", "ui_right");
	Vector2 velocity = get_velocity();

	if (direction != 0.0) {
		velocity.x = direction * speed;
	} else {
		velocity.x = Math::move_toward(velocity.x, 0.0, speed * delta);
	}

	set_velocity(velocity);
	move_and_slide();
}