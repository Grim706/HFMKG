#include "GameOverScreen.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/variant.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/json.hpp>
#include <godot_cpp/classes/line_edit.hpp>
#include <godot_cpp/classes/dir_access.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include "GameState.h"
#include "TopScores.h"
#include "SetDePrueba.h"

using namespace godot;

static String get_top_scores_path() {
    const String raw_path = "res://Scores/top_scores.json";
    return ProjectSettings::get_singleton()->globalize_path(raw_path).simplify_path();
}

static void load_top_scores(TopScores *board) {
    if (board == nullptr) {
        return;
    }

    const String path = get_top_scores_path();
    if (!FileAccess::file_exists(path)) {
        return;
    }

    Ref<FileAccess> read_file = FileAccess::open(path, FileAccess::READ);
    if (read_file.is_null()) {
        return;
    }

    Variant parsed = JSON::parse_string(read_file->get_as_text());
    if (parsed.get_type() != Variant::ARRAY) {
        return;
    }

    Array list = parsed;
    for (int i = 0; i < list.size(); ++i) {
        if (list[i].get_type() == Variant::DICTIONARY) {
            Dictionary entry = list[i];
            String prev_player = entry.get("player", "Player");
            int prev_score = entry.get("score", 0);
            board->submit_score(prev_player, prev_score);
        }
    }
}

void GameOverScreen::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_confirm_pressed"), &GameOverScreen::_on_confirm_pressed);
    ClassDB::bind_method(D_METHOD("_on_name_submitted", "p_text"), &GameOverScreen::_on_name_submitted);
}

void GameOverScreen::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    game_over_label = Object::cast_to<RichTextLabel>(get_node_or_null(NodePath("Center/GameOver")));
    name_input = Object::cast_to<LineEdit>(get_node_or_null(NodePath("LineEdit")));
    confirm_button = Object::cast_to<Button>(get_node_or_null(NodePath("Button")));
    player_name = "";

    //int score = 0;
    /*
    Node *n = (get_tree() != nullptr) ? get_tree()->get_current_scene() : nullptr;
    SetDePrueba *state = Object::cast_to<SetDePrueba>(n);
    if (state != nullptr) {
        set_score(state->get_score());
    }else {
        UtilityFunctions::print("Player: no se encontro el nodo SetDePrueba en la escena actual del gameover");
    }*/
    /*
    Node *gm = get_node_or_null("/root/GameManager");
    if (gm != nullptr) {
        int final_score = int(gm->call("get_score"));
        set_score(final_score);
    }*/
    /*
    Node *transition = get_node_or_null("/root/SceneTransition");
    if (transition != nullptr) {
        Variant has_score_var = transition->call("get_has_pending_score");
        if (bool(has_score_var)) {
            int final_score = int(transition->get("pending_score"));
            set_score(final_score);
            transition->call("clear_pending_score");
        }
    }*/
    Node *transition = get_node_or_null(NodePath("/root/SceneTransitionGlobal"));
    if (transition != nullptr) {
        Variant has_score_var = transition->call("get_has_pending_score");
        if (bool(has_score_var)) {
            int final_score = int(transition->get("pending_score"));
            UtilityFunctions::print("GameOverScreen: Puntaje recibido de SceneTransition: ", final_score);
            set_score(final_score);
            transition->call("clear_pending_score");
        }else {
            UtilityFunctions::print("GameOverScreen: No hay puntaje pendiente en SceneTransition.");
        }
    }/*
        if (game_over_label != nullptr) {
        String texto = String("[center][wave]GAME OVER\nSCORE: ") + String::num_int64(score) + String(" [/wave][/center]");
        game_over_label->set_text(texto);
    }
    */

    Ref<TopScores> board;
    board.instantiate();
    load_top_scores(*board);
    score_eligible = board->can_submit_score(score);

    if (name_input != nullptr) {
        name_input->clear();
        name_input->set_visible(score_eligible);
        if (score_eligible) {
            name_input->grab_focus();
        } else if (game_over_label != nullptr) {
            set_score(score);
        }
        Callable submit_cb(this, "_on_name_submitted");
        if (!name_input->is_connected("text_submitted", submit_cb)) {
            name_input->connect("text_submitted", submit_cb);
        }
    }

    if (confirm_button != nullptr) {
        Callable press_cb(this, "_on_confirm_pressed");
        if (!confirm_button->is_connected("pressed", press_cb)) {
            confirm_button->connect("pressed", press_cb);
        }
    }
}
void GameOverScreen::set_score(int p_score) {
    score = p_score;
    if (game_over_label != nullptr) {
        String texto = String("[center][wave]GAME OVER\nSCORE: ") + String::num_int64(score) + String(" [/wave][/center]");
        game_over_label->set_text(texto);
    }
}

void GameOverScreen::_on_confirm_pressed() {
    if (name_input == nullptr) {
        return;
    }
    _on_name_submitted(name_input->get_text());
}

void GameOverScreen::_on_name_submitted(const String &p_text) {
    if (!score_eligible) {
        SceneTree *tree = get_tree();
        if (tree != nullptr) {
            tree->change_scene_to_file("res://Scenes/Game/scoreboard.tscn");
        }
        return;
    }

    String limpio = p_text.strip_edges();
    if (limpio.is_empty()) {
        if (name_input != nullptr) {
            name_input->set_placeholder("Debes escribir un nombre...");
            name_input->grab_focus();
        }
        return;
    }

    player_name = limpio;
    //UtilityFunctions::print("Jugador en Game Over: ", player_name);

    if (name_input != nullptr) {
        name_input->set_editable(false);
    }
    if (confirm_button != nullptr) {
        confirm_button->set_disabled(true);
    }
    /* Node *curtain = get_node_or_null(NodePath("/root/Curtain"));
    if (curtain != nullptr && curtain->has_method("change_scene_to_file")) {
        curtain->call("change_scene_to_file", "res://UI/MainScreens/menu_screen.tscn");
        return;
    }
*/
save_score_to_disk(player_name, score);
    SceneTree *tree = get_tree();
    if (tree != nullptr) {
        tree->change_scene_to_file("res://Scenes/Game/scoreboard.tscn");
    }
}

void GameOverScreen::save_score_to_disk(const String& p_player, int p_score) {
    const String path = get_top_scores_path();
    Ref<TopScores> board;
    board.instantiate();

    load_top_scores(*board);

    board->submit_score(p_player, p_score);
    String folder = path.get_base_dir();
    if (!DirAccess::dir_exists_absolute(folder)) {
        DirAccess::make_dir_recursive_absolute(folder);
    }

    Ref<FileAccess> write_file = FileAccess::open(path, FileAccess::WRITE);
    if (write_file.is_valid()) {
        String json_text = JSON::stringify(board->get_ranking(), "\t");
        write_file->store_string(json_text);
        write_file->flush();
    } else {
     //   UtilityFunctions::push_error("No se pudo abrir para escritura: " + path);
    }
}