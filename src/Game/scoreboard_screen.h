#ifndef SCOREBOARD_SCREEN_H
#define SCOREBOARD_SCREEN_H

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/rich_text_label.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>

#include "TopScores.h"

namespace godot {

class ScoreboardScreen : public Control {
    GDCLASS(ScoreboardScreen, Control)

private:
    RichTextLabel* rich_text = nullptr;
    Button* continue_button = nullptr;
    Ref<TopScores> scores_board;
    String next_scene_path = "res://Scenes/Game/menu.tscn";

    void load_scores_from_disk();
    void refresh_ui();
    void _on_continue_pressed();

protected:
    static void _bind_methods();

public:
    ScoreboardScreen();
    void _ready() override;

    void set_next_scene_path(const String& path);
    String get_next_scene_path() const;
};

} // namespace godot

#endif // SCOREBOARD_SCREEN_H