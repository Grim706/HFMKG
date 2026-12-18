// En Cofre.h
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/classes/viewport.hpp>
using namespace godot;

class Cofre : public Node2D {
    GDCLASS(Cofre, Node2D);

private:
    bool is_opened = false;
    bool player_in_range = false;
    AudioStreamPlayer2D *open_sfx = nullptr;
    Ref<PackedScene> item_scene;
    Vector2 launch_impulse = Vector2(160.0f, -120.0f); // +X derecha, -Y ligero salto hacia arriba

protected:
    static void _bind_methods();
    enum Items {
        HEART,
        HEALTH_POTION,
        SPEED_POTION,
        INVINCIBILITY_POTION,
        COIN,
    };

public:
    void _ready() override;
    void _unhandled_input(const Ref<InputEvent> &p_event) override;

    void set_item_scene(const Ref<PackedScene> &p_scene);
    Ref<PackedScene> get_item_scene() const;

    void set_launch_impulse(const Vector2 &p_impulse);
    Vector2 get_launch_impulse() const;

    void _on_body_entered(Node2D *p_body);
    void _on_body_exited(Node2D *p_body);
    void open_chest();
    void stop_open_sfx();
    void interact();
};