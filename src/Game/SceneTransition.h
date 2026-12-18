
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/canvas_layer.hpp"
#include "godot_cpp/classes/color_rect.hpp"
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/tween.hpp>
#include <godot_cpp/classes/property_tweener.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/engine.hpp>

namespace godot {
class SceneTransition : public Node {
    GDCLASS(SceneTransition, Node);

    CanvasLayer *layer_node = nullptr;
    ColorRect *fade_rect = nullptr;
    String pending_scene_path;
    bool is_transitioning = false;

    void _on_fade_in_finished();
    void _on_fade_out_finished();

    int pending_score = 0;
    bool has_pending_score = false;

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void fade_to_scene(const String &p_scene_path, double p_duration = 0.5, double p_hold_time = 0.0);
    bool get_is_transitioning() const { return is_transitioning; }

    void set_pending_score(int p_score);
    int get_pending_score() const;
    bool get_has_pending_score() const;
    void clear_pending_score();
};}