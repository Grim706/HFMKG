#ifndef MENU_H
#define MENU_H

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/option_button.hpp>
#include <godot_cpp/classes/slider.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/texture_rect.hpp>

namespace godot {

class Menu : public Control {
    GDCLASS(Menu, Control);

private:
    static constexpr const char *SETTINGS_PATH = "user://settings.cfg";

    Control *main_menu_panel = nullptr;
    Control *options_panel = nullptr;
    Control *video_panel = nullptr;
    Control *audio_panel = nullptr;

    OptionButton *resolution_option = nullptr;
    Button *fullscreen_button = nullptr;
    Slider *master_slider = nullptr;
    Slider *music_slider = nullptr;
    Slider *sfx_slider = nullptr;
    BaseButton *back_button = nullptr;
    Control *tutorial_panel = nullptr;
    TextureRect *tutorial_texture = nullptr;

    double master_volume = 1.0;
    double music_volume = 1.0;
    double sfx_volume = 1.0;
    int resolution_index = 2; // 1280x720 default
    bool fullscreen_enabled = false;

    void set_bus_volume_linear(const StringName &bus_name, double linear_value);
    void apply_resolution_index(int index);
    void apply_fullscreen(bool enabled);
    void save_settings() const;
    void load_and_apply_settings();

protected:
    void update_menu_visibility(bool show_main, bool show_options, bool show_video, bool show_audio);
    static void _bind_methods();

public:
    Menu();
    ~Menu();

    void _ready() override;

    void on_play_pressed();
    void on_quit_pressed();
    void on_option_pressed();
    void on_back_pressed();
    void on_video_tab_pressed();
    void on_audio_tab_pressed();
    void on_tutorial_pressed();

    void on_resolution_selected(int index);
    void on_fullscreen_pressed();

    void on_master_volume_changed(double value);
    void on_music_volume_changed(double value);
    void on_sfx_volume_changed(double value);
};

} // namespace godot

#endif