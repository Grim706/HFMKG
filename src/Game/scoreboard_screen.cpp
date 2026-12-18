#include "scoreboard_screen.h"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/json.hpp>
#include <godot_cpp/classes/rich_text_label.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

ScoreboardScreen::ScoreboardScreen() {
    scores_board.instantiate();
}

void ScoreboardScreen::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_continue_pressed"), &ScoreboardScreen::_on_continue_pressed);
    ClassDB::bind_method(D_METHOD("set_next_scene_path", "path"), &ScoreboardScreen::set_next_scene_path);
    ClassDB::bind_method(D_METHOD("get_next_scene_path"), &ScoreboardScreen::get_next_scene_path);

    ADD_PROPERTY(PropertyInfo(Variant::STRING, "next_scene_path", PROPERTY_HINT_FILE, "*.tscn"),
                 "set_next_scene_path", "get_next_scene_path");
}

void ScoreboardScreen::_ready() {
    // Evita ejecutar lógica de juego dentro del editor de Godot
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    rich_text = get_node<RichTextLabel>("RichTextLabel");
    continue_button = get_node<Button>("Button");

    if (continue_button != nullptr) {
        continue_button->connect("pressed", Callable(this, "_on_continue_pressed"));
    }

    load_scores_from_disk();
    refresh_ui();
}

void ScoreboardScreen::load_scores_from_disk() {
    scores_board->clear();

    const String path = "res://Scores/top_scores.json";
    if (!FileAccess::file_exists(path)) {
        return;
    }

    Ref<FileAccess> file = FileAccess::open(path, FileAccess::READ);
    if (file.is_null()) {
        return;
    }

    Variant parsed = JSON::parse_string(file->get_as_text());
    if (parsed.get_type() != Variant::ARRAY) {
        return;
    }

    Array list = parsed;
    for (int i = 0; i < list.size(); ++i) {
        if (list[i].get_type() == Variant::DICTIONARY) {
            Dictionary entry = list[i];
            String player = entry.get("player", "Player");
            int score = entry.get("score", 0);
            scores_board->submit_score(player, score);
        }
    }
}

void ScoreboardScreen::refresh_ui() {
    if (rich_text == nullptr) {
        return;
    }

    rich_text->set_use_bbcode(true);
    rich_text->clear();

    Array ranking = scores_board->get_ranking();
    if (ranking.is_empty()) {
        rich_text->append_text("[center][wave]Sin puntuaciones todavia[/wave][/center]");
        return;
    }

    rich_text->append_text("[center][b][wave]TOP 20 SCORES\n\n");
    for (int i = 0; i < ranking.size(); ++i) {
        Dictionary item = ranking[i];
        int rank = item["rank"];
        String player = item["player"];
        int score = item["score"];

        String line = vformat("#%d  %s  -  %d\n", rank, player, score);
        rich_text->append_text(line);
    }
    rich_text->append_text("[/wave][/b][/center]");
}

void ScoreboardScreen::_on_continue_pressed() {
    if (get_tree() != nullptr && !next_scene_path.is_empty()) {
        get_tree()->change_scene_to_file(next_scene_path);
    }
}

void ScoreboardScreen::set_next_scene_path(const String& path) {
    next_scene_path = path;
}

String ScoreboardScreen::get_next_scene_path() const {
    return next_scene_path;
}