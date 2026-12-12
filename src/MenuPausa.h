#pragma once

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event.hpp>

using namespace godot;

class MenuPausa : public Control {
    GDCLASS(MenuPausa, Control);

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _input(const Ref<InputEvent> &p_event) override;

    void toggle_pause();
    void _on_resume_button_pressed();
    void _on_option_button_pressed();
    void _on_main_menu_button_pressed();
    void _on_exit_button_pressed();
    void HudPlayer();
};