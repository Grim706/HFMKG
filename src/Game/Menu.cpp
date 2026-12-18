#include "Menu.h"

#include <godot_cpp/classes/audio_server.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/config_file.hpp>
#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/texture_rect.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

Menu::Menu() {}

Menu::~Menu() {}

void Menu::_bind_methods() {
    ClassDB::bind_method(D_METHOD("on_play_pressed"), &Menu::on_play_pressed);
    ClassDB::bind_method(D_METHOD("on_quit_pressed"), &Menu::on_quit_pressed);
    ClassDB::bind_method(D_METHOD("on_option_pressed"), &Menu::on_option_pressed);
    ClassDB::bind_method(D_METHOD("on_back_pressed"), &Menu::on_back_pressed);
    ClassDB::bind_method(D_METHOD("on_video_tab_pressed"), &Menu::on_video_tab_pressed);
    ClassDB::bind_method(D_METHOD("on_audio_tab_pressed"), &Menu::on_audio_tab_pressed);

    ClassDB::bind_method(D_METHOD("on_resolution_selected", "index"), &Menu::on_resolution_selected);
    ClassDB::bind_method(D_METHOD("on_fullscreen_pressed"), &Menu::on_fullscreen_pressed);

    ClassDB::bind_method(D_METHOD("on_master_volume_changed", "value"), &Menu::on_master_volume_changed);
    ClassDB::bind_method(D_METHOD("on_music_volume_changed", "value"), &Menu::on_music_volume_changed);
    ClassDB::bind_method(D_METHOD("on_sfx_volume_changed", "value"), &Menu::on_sfx_volume_changed);

    ClassDB::bind_method(D_METHOD("on_tutorial_pressed"), &Menu::on_tutorial_pressed);
}

void Menu::_ready() {
    main_menu_panel = Object::cast_to<Control>(find_child("mainmenu", true, false));
    if (main_menu_panel) {
        main_menu_panel->set_anchors_preset(Control::PRESET_CENTER);
        main_menu_panel->set_custom_minimum_size(Vector2(412.0, 456.0));
    }
    options_panel = Object::cast_to<Control>(find_child("options", true, false));
    video_panel = Object::cast_to<Control>(get_node_or_null("ColorRect/video"));
    if (!video_panel) {
        video_panel = Object::cast_to<Control>(find_child("video", true, false));
    }
    audio_panel = Object::cast_to<Control>(get_node_or_null("ColorRect/audio"));
    if (!audio_panel) {
        audio_panel = Object::cast_to<Control>(find_child("audio", true, false));
    }

    if (Button *play_btn = Object::cast_to<Button>(find_child("Play", true, false))) {
        play_btn->connect("pressed", Callable(this, "on_play_pressed"));
    }
    if (Button *quit_btn = Object::cast_to<Button>(find_child("Quit", true, false))) {
        quit_btn->connect("pressed", Callable(this, "on_quit_pressed"));
    }
    if (Button *option_btn = Object::cast_to<Button>(find_child("Option", true, false))) {
        option_btn->connect("pressed", Callable(this, "on_option_pressed"));
    }

    back_button = Object::cast_to<BaseButton>(find_child("back", true, false));
    if (back_button) {
        Callable back_cb(this, "on_back_pressed");
        if (!back_button->is_connected("pressed", back_cb)) {
            back_button->connect("pressed", back_cb);
        }
    }

    if (Button *video_btn = Object::cast_to<Button>(find_child("videobutton", true, false))) {
        video_btn->connect("pressed", Callable(this, "on_video_tab_pressed"));
    }
    if (Button *audio_btn = Object::cast_to<Button>(find_child("audiobutton", true, false))) {
        audio_btn->connect("pressed", Callable(this, "on_audio_tab_pressed"));
    }

    resolution_option = Object::cast_to<OptionButton>(find_child("resolution", true, false));
    if (resolution_option) {
        resolution_option->clear();
        resolution_option->add_item("1920x1080", 0);
        resolution_option->add_item("1600x900", 1);
        resolution_option->add_item("1280x720", 2);
        resolution_option->connect("item_selected", Callable(this, "on_resolution_selected"));
    }

    fullscreen_button = Object::cast_to<Button>(find_child("fullscreen", true, false));
    if (fullscreen_button) {
        fullscreen_button->connect("pressed", Callable(this, "on_fullscreen_pressed"));
    }

    master_slider = Object::cast_to<Slider>(find_child("master", true, false));
    if (master_slider) {
        master_slider->set_min(0.0);
        master_slider->set_max(1.0);
        master_slider->set_step(0.01);
        master_slider->connect("value_changed", Callable(this, "on_master_volume_changed"));
    }

    music_slider = Object::cast_to<Slider>(find_child("music", true, false));
    if (music_slider) {
        music_slider->set_min(0.0);
        music_slider->set_max(1.0);
        music_slider->set_step(0.01);
        music_slider->connect("value_changed", Callable(this, "on_music_volume_changed"));
    }

    sfx_slider = Object::cast_to<Slider>(find_child("sfx", true, false));
    if (sfx_slider) {
        sfx_slider->set_min(0.0);
        sfx_slider->set_max(1.0);
        sfx_slider->set_step(0.01);
        sfx_slider->connect("value_changed", Callable(this, "on_sfx_volume_changed"));
    }

    tutorial_panel = Object::cast_to<Control>(find_child("tutorial_panel", true, false));
    if (tutorial_panel) {
        tutorial_panel->set_visible(false);
        tutorial_panel->set_z_index(100);
        tutorial_panel->set_custom_minimum_size(Vector2(750, 550));

        tutorial_texture = Object::cast_to<TextureRect>(tutorial_panel->find_child("TextureRect", true, false));
        if (!tutorial_texture) {
            tutorial_texture = Object::cast_to<TextureRect>(find_child("TextureRect", true, false));
        }
        if (tutorial_texture) {
            Ref<Texture2D> tutorial_image =
                ResourceLoader::get_singleton()->load("res://Assets/miscellaneous/tutorial.png");
            if (tutorial_image.is_valid()) {
                tutorial_texture->set_texture(tutorial_image);
                tutorial_texture->set_custom_minimum_size(Vector2(750, 550));
                tutorial_texture->set_stretch_mode(TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
                tutorial_texture->set_expand_mode(TextureRect::EXPAND_FIT_WIDTH_PROPORTIONAL);
            } else {
                UtilityFunctions::push_warning("Menu: tutorial texture could not be loaded");
            }
        }
    }

    if (Button *tutorial_btn = Object::cast_to<Button>(find_child("Tutorial", true, false))) {
        tutorial_btn->connect("pressed", Callable(this, "on_tutorial_pressed"));
    }

    load_and_apply_settings();
    update_menu_visibility(true, false, false, false);
}

void Menu::load_and_apply_settings() {
    Ref<ConfigFile> cfg;
    cfg.instantiate();
    if (cfg->load(SETTINGS_PATH) == OK) {
        master_volume = cfg->get_value("audio", "master", 1.0);
        music_volume = cfg->get_value("audio", "music", 1.0);
        sfx_volume = cfg->get_value("audio", "sfx", 1.0);
        resolution_index = cfg->get_value("video", "resolution_index", 2);
        fullscreen_enabled = cfg->get_value("video", "fullscreen", false);
    }

    set_bus_volume_linear(StringName("Master"), master_volume);
    set_bus_volume_linear(StringName("Music"), music_volume);
    set_bus_volume_linear(StringName("SFX"), sfx_volume);

    apply_fullscreen(fullscreen_enabled);
    if (!fullscreen_enabled) {
        apply_resolution_index(resolution_index);
    }

    if (master_slider) master_slider->set_value_no_signal(master_volume);
    if (music_slider) music_slider->set_value_no_signal(music_volume);
    if (sfx_slider) sfx_slider->set_value_no_signal(sfx_volume);
    if (fullscreen_button) {
        fullscreen_button->set_text(fullscreen_enabled ? "ACTIVADO" : "DESACTIVADO");
    }
    if (resolution_option) resolution_option->select(resolution_index);
}

void Menu::save_settings() const {
    Ref<ConfigFile> cfg;
    cfg.instantiate();
    cfg->set_value("audio", "master", master_volume);
    cfg->set_value("audio", "music", music_volume);
    cfg->set_value("audio", "sfx", sfx_volume);
    cfg->set_value("video", "resolution_index", resolution_index);
    cfg->set_value("video", "fullscreen", fullscreen_enabled);
    Error err = cfg->save(SETTINGS_PATH);
    if (err != OK) {
        UtilityFunctions::push_warning("Menu: failed to save settings to ", SETTINGS_PATH);
    }
}

void Menu::on_play_pressed() {
    save_settings();
    SceneTree *tree = get_tree();
    if (tree) {
        tree->change_scene_to_file("res://Scenes/Game/Game.tscn");
    }
}

void Menu::on_quit_pressed() {
    save_settings();
    SceneTree *tree = get_tree();
    if (tree) {
        tree->quit();
    }
}

void Menu::on_option_pressed() {
    update_menu_visibility(false, true, false, false);
}

void Menu::on_video_tab_pressed() {
    update_menu_visibility(false, false, true, false);
}

void Menu::on_audio_tab_pressed() {
    update_menu_visibility(false, false, false, true);
}

void Menu::on_back_pressed() {

    if (tutorial_panel && tutorial_panel->is_visible()) {
        update_menu_visibility(true, false, false, false);
        return;
    }

    bool in_subpanel = (video_panel && video_panel->is_visible()) ||
                       (audio_panel && audio_panel->is_visible());

    if (in_subpanel) {
        update_menu_visibility(false, true, false, false);
        return;
    }

    update_menu_visibility(true, false, false, false);
}

void Menu::apply_resolution_index(int index) {
    Vector2i target_size(1280, 720);
    if (index == 0) {
        target_size = Vector2i(1920, 1080);
    } else if (index == 1) {
        target_size = Vector2i(1600, 900);
    }

    DisplayServer *ds = DisplayServer::get_singleton();
    if (ds) {
        ds->window_set_size(target_size);
        UtilityFunctions::print("Window mode: ", ds->window_get_mode(), " | Size: ", ds->window_get_size());
    }
}

void Menu::apply_fullscreen(bool enabled) {
    DisplayServer *ds = DisplayServer::get_singleton();
    if (ds) {
        ds->window_set_mode(enabled ? DisplayServer::WINDOW_MODE_FULLSCREEN : DisplayServer::WINDOW_MODE_WINDOWED);
    }
}

void Menu::on_resolution_selected(int index) {
    resolution_index = index;
    apply_resolution_index(index);
    save_settings();
}

void Menu::on_fullscreen_pressed() {
    fullscreen_enabled = !fullscreen_enabled;
    apply_fullscreen(fullscreen_enabled);
    if (fullscreen_button) {
        fullscreen_button->set_text(fullscreen_enabled ? "ACTIVADO" : "DESACTIVADO");
    }
    save_settings();
}

void Menu::set_bus_volume_linear(const StringName &bus_name, double linear_value) {
    AudioServer *as = AudioServer::get_singleton();
    if (!as) {
        return;
    }
    int bus_idx = as->get_bus_index(bus_name);
    if (bus_idx < 0) {
        UtilityFunctions::push_warning("Menu: audio bus not found -> ", bus_name);
        return;
    }
    if (linear_value <= 0.0001) {
        as->set_bus_mute(bus_idx, true);
    } else {
        as->set_bus_mute(bus_idx, false);
        as->set_bus_volume_db(bus_idx, Math::linear_to_db(linear_value));
    }
}

void Menu::on_master_volume_changed(double value) {
    master_volume = value;
    set_bus_volume_linear(StringName("Master"), value);
    save_settings();
}

void Menu::on_music_volume_changed(double value) {
    music_volume = value;
    set_bus_volume_linear(StringName("Music"), value);
    save_settings();
}

void Menu::on_sfx_volume_changed(double value) {
    sfx_volume = value;
    set_bus_volume_linear(StringName("SFX"), value);
    save_settings();
}

void Menu::on_tutorial_pressed() {
    update_menu_visibility(false, false, false, false);

    if (tutorial_panel) {
        tutorial_panel->set_visible(true);
        tutorial_panel->set_z_index(100);
        tutorial_panel->move_to_front();
    }

    if (tutorial_texture) {
        tutorial_texture->set_visible(true);
    }

    if (back_button) {
        back_button->set_visible(true);
        back_button->set_z_index(101);
        back_button->move_to_front();
    }
}

void Menu::update_menu_visibility(bool show_main, bool show_options, bool show_video, bool show_audio) {
    if (main_menu_panel) main_menu_panel->set_visible(show_main);
    if (options_panel) options_panel->set_visible(show_options);
    if (video_panel) video_panel->set_visible(show_video);
    if (audio_panel) audio_panel->set_visible(show_audio);
    if (tutorial_panel) tutorial_panel->set_visible(false);

    bool in_options_flow = show_options || show_video || show_audio;
    if (back_button) {
        back_button->set_visible(in_options_flow);
    }
}