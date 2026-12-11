#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include "item_data.h"

namespace godot {

class Player : public CharacterBody2D {
	GDCLASS(Player, CharacterBody2D);

private:
	double speed = 100.0;
	double base_speed = 100.0;
	double jump_velocity = -300.0;

	double max_health = 100.0;
	double current_health = 100.0;

	double invincibility_timer = 0.0;
	double speed_boost_timer = 0.0;

	// AnimatedSprite2D* animated_sprite = nullptr;

protected:
	static void _bind_methods();

public:
	Player();
	~Player();
	void _ready() override;
	void _physics_process(double delta) override;

	void _on_item_used(const Ref<ItemData> &p_item);
	void take_damage(double p_amount);
	double get_health() const { return current_health; }
	double get_max_health() const { return max_health; }
	bool is_invincible() const { return invincibility_timer > 0.0; }
};

}