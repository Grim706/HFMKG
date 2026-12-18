#include "SceneTransition.h"

using namespace godot;

void SceneTransition::_bind_methods() {
    ClassDB::bind_method(D_METHOD("fade_to_scene", "scene_path", "duration", "hold_time"),
                           &SceneTransition::fade_to_scene, DEFVAL(0.5), DEFVAL(0.0));
    ClassDB::bind_method(D_METHOD("get_is_transitioning"), &SceneTransition::get_is_transitioning);
    ClassDB::bind_method(D_METHOD("_on_fade_in_finished"), &SceneTransition::_on_fade_in_finished);
    ClassDB::bind_method(D_METHOD("_on_fade_out_finished"), &SceneTransition::_on_fade_out_finished);

    ClassDB::bind_method(D_METHOD("set_pending_score", "p_score"), &SceneTransition::set_pending_score);
    ClassDB::bind_method(D_METHOD("get_pending_score"), &SceneTransition::get_pending_score);
    ClassDB::bind_method(D_METHOD("get_has_pending_score"), &SceneTransition::get_has_pending_score);
    ClassDB::bind_method(D_METHOD("clear_pending_score"), &SceneTransition::clear_pending_score);

    ADD_PROPERTY(PropertyInfo(Variant::INT, "pending_score"), "set_pending_score", "get_pending_score");
}

void SceneTransition::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    layer_node = memnew(CanvasLayer);
    layer_node->set_layer(100);
    add_child(layer_node);

    fade_rect = memnew(ColorRect);
    fade_rect->set_color(Color(0.0, 0.0, 0.0, 0.0));
    fade_rect->set_anchors_preset(Control::PRESET_FULL_RECT);
    fade_rect->set_mouse_filter(Control::MOUSE_FILTER_IGNORE);
    layer_node->add_child(fade_rect);
}

void SceneTransition::fade_to_scene(const String &p_scene_path, double p_duration, double p_hold_time) {
    if (is_transitioning || p_scene_path.is_empty() || fade_rect == nullptr) {
        return;
    }

    is_transitioning = true;
    pending_scene_path = p_scene_path;
    fade_rect->set_mouse_filter(Control::MOUSE_FILTER_STOP);

    Ref<Tween> tween = create_tween();
    if (!tween.is_valid()) {
        _on_fade_in_finished();
        return;
    }

    if (p_hold_time > 0.0) {
        tween->tween_interval(p_hold_time);
    }

    tween->tween_property(fade_rect, "color:a", 1.0, p_duration)
         ->set_trans(Tween::TRANS_SINE)
         ->set_ease(Tween::EASE_IN_OUT);
    tween->connect("finished", Callable(this, "_on_fade_in_finished"));
}

void SceneTransition::_on_fade_in_finished() {
    SceneTree *tree = get_tree();
    if (tree != nullptr && !pending_scene_path.is_empty()) {
        Error err = tree->change_scene_to_file(pending_scene_path);
        if (err != OK) {
            UtilityFunctions::push_error("SceneTransition: error al cambiar a ", pending_scene_path);
        }
    }

    if (fade_rect == nullptr) {
        is_transitioning = false;
        return;
    }

    Ref<Tween> tween = create_tween();
    if (tween.is_valid()) {
        tween->tween_property(fade_rect, "color:a", 0.0, 0.35)
             ->set_trans(Tween::TRANS_SINE)
             ->set_ease(Tween::EASE_IN_OUT);
        tween->connect("finished", Callable(this, "_on_fade_out_finished"));
    } else {
        fade_rect->set_color(Color(0.0, 0.0, 0.0, 0.0));
        _on_fade_out_finished();
    }
}

void SceneTransition::_on_fade_out_finished() {
    if (fade_rect != nullptr) {
        fade_rect->set_mouse_filter(Control::MOUSE_FILTER_IGNORE);
    }
    pending_scene_path = "";
    is_transitioning = false;
}
void SceneTransition::set_pending_score(int p_score) {
    pending_score = p_score;
    has_pending_score = true;
}

int SceneTransition::get_pending_score() const {
    return pending_score;
}

bool SceneTransition::get_has_pending_score() const {
    return has_pending_score;
}

void SceneTransition::clear_pending_score() {
    pending_score = 0;
    has_pending_score = false;
}