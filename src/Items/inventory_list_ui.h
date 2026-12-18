#ifndef INVENTORY_LIST_UI_H
#define INVENTORY_LIST_UI_H

#include "inventory.h"
#include "item_data.h"

#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/line_edit.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

class InventoryListUI : public Control {
    GDCLASS(InventoryListUI, Control)

private:
    Inventory *inventory = nullptr;
    AnimationPlayer *anim_player = nullptr;
    LineEdit *search_bar = nullptr;
    VBoxContainer *item_list_container = nullptr;
    Camera2D *camera = nullptr;

    bool is_open = false;
    Vector2 default_camera_offset;
    Vector2 default_camera_zoom;

    void _on_search_changed(const String &p_text);
    void _on_inventory_changed();
    void _on_use_button_pressed(const String &p_item_id);
    void _rebuild_list(const String &p_filter = "");

protected:
    static void _bind_methods();

public:
    InventoryListUI() = default;
    ~InventoryListUI() override = default;

    void _ready() override;
    void _unhandled_input(const Ref<InputEvent> &p_event) override;

    void set_inventory(Inventory *p_inventory);
    Inventory *get_inventory() const;

    void open_ui();
    void close_ui();
    void toggle_ui();
    bool get_is_open() const;
};

} // namespace godot

#endif // INVENTORY_LIST_UI_H