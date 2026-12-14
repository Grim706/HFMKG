#include "MenuPausa.h"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "inventory_list_ui.h"

using namespace godot;

void MenuPausa::_bind_methods() {
    ClassDB::bind_method(D_METHOD("toggle_pause"), &MenuPausa::toggle_pause);
    ClassDB::bind_method(D_METHOD("_on_resume_button_pressed"), &MenuPausa::_on_resume_button_pressed);
    ClassDB::bind_method(D_METHOD("_on_option_button_pressed"), &MenuPausa::_on_option_button_pressed);
    ClassDB::bind_method(D_METHOD("_on_main_menu_button_pressed"), &MenuPausa::_on_main_menu_button_pressed);
    ClassDB::bind_method(D_METHOD("_on_exit_button_pressed"), &MenuPausa::_on_exit_button_pressed);
}

void MenuPausa::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    // Necesario para que el menú siga recibiendo entrada y botones cuando el árbol está pausado
    set_process_mode(Node::PROCESS_MODE_ALWAYS);
    set_visible(false);

    Button *resume_btn = Object::cast_to<Button>(find_child("ResumeButton", true, false));
    Button *option_btn = Object::cast_to<Button>(find_child("OptionButton", true, false));
    Button *main_menu_btn = Object::cast_to<Button>(find_child("MainMenuButton", true, false));
    Button *exit_btn = Object::cast_to<Button>(find_child("ExitButton", true, false));

    if (resume_btn != nullptr) {
        resume_btn->connect("pressed", Callable(this, "_on_resume_button_pressed"));
    }
    if (option_btn != nullptr) {
        option_btn->connect("pressed", Callable(this, "_on_option_button_pressed"));
    }
    if (main_menu_btn != nullptr) {
        main_menu_btn->connect("pressed", Callable(this, "_on_main_menu_button_pressed"));
    }
    if (exit_btn != nullptr) {
        exit_btn->connect("pressed", Callable(this, "_on_exit_button_pressed"));
    }
}

void MenuPausa::_input(const Ref<InputEvent> &p_event) {
    if (Engine::get_singleton()->is_editor_hint() || !p_event.is_valid()) {
        return;
    }

    if (p_event->is_action_pressed("Pause")) {
        SceneTree *tree = get_tree();
        Node *scene = tree != nullptr ? tree->get_current_scene() : nullptr;
        InventoryListUI *inventory_ui = scene != nullptr
                                            ? Object::cast_to<InventoryListUI>(
                                                  scene->find_child("InventoryListUI", true, false))
                                            : nullptr;
        if (inventory_ui != nullptr && inventory_ui->get_is_open()) {
            return;
        }

        toggle_pause();
    }
}

void MenuPausa::HudPlayer() {
    SceneTree *tree = get_tree();
    if (tree == nullptr || tree->get_current_scene() == nullptr) {
        return;
    }

    bool paused = tree->is_paused();
    Node *player_node = tree->get_current_scene()->find_child("Player", true, false);
    if (player_node != nullptr) {
        CanvasLayer *hud_layer = Object::cast_to<CanvasLayer>(player_node->find_child("CanvasLayer", true, false));
        if (hud_layer != nullptr) {
            hud_layer->set_visible(!paused);
        }
    }
}

void MenuPausa::toggle_pause() {
    SceneTree *tree = get_tree();
    if (tree == nullptr) {
        return;
    }

    bool next_paused = !tree->is_paused();
    tree->set_pause(next_paused);
    set_visible(next_paused);
    HudPlayer();
}

void MenuPausa::_on_resume_button_pressed() {
    toggle_pause();
}

void MenuPausa::_on_option_button_pressed() {
    // Aquí puedes mostrar tu panel de opciones o instanciar tu escena de opciones
    UtilityFunctions::print("MenuPausa: opciones presionado");
}

void MenuPausa::_on_main_menu_button_pressed() {
    SceneTree *tree = get_tree();
    if (tree == nullptr) {
        return;
    }

    tree->set_pause(false);
    set_visible(false);

    Node *transition = get_node_or_null(NodePath("/root/SceneTransition"));
    if (transition != nullptr) {
        transition->call("fade_to_scene", "res://Scenes/menu.tscn", 0.4, 0.0);
    } else {
        tree->change_scene_to_file("res://Scenes/menu.tscn");
    }
}

void MenuPausa::_on_exit_button_pressed() {
    SceneTree *tree = get_tree();
    if (tree != nullptr) {
        tree->set_pause(false);
        tree->quit();
    }
}