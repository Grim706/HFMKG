#include "inventory_list_ui.h"

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/texture_rect.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void InventoryListUI::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_inventory", "inventory"), &InventoryListUI::set_inventory);
    ClassDB::bind_method(D_METHOD("get_inventory"), &InventoryListUI::get_inventory);

    ClassDB::bind_method(D_METHOD("open_ui"), &InventoryListUI::open_ui);
    ClassDB::bind_method(D_METHOD("close_ui"), &InventoryListUI::close_ui);
    ClassDB::bind_method(D_METHOD("toggle_ui"), &InventoryListUI::toggle_ui);
    ClassDB::bind_method(D_METHOD("get_is_open"), &InventoryListUI::get_is_open);

    ClassDB::bind_method(D_METHOD("_on_search_changed", "text"), &InventoryListUI::_on_search_changed);
    ClassDB::bind_method(D_METHOD("_on_inventory_changed"), &InventoryListUI::_on_inventory_changed);
    ClassDB::bind_method(D_METHOD("_on_use_button_pressed", "item_id"), &InventoryListUI::_on_use_button_pressed);

    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "inventory", PROPERTY_HINT_NODE_TYPE, "Inventory"), "set_inventory", "get_inventory");
}

void InventoryListUI::_ready() {
    anim_player = get_node<AnimationPlayer>(NodePath("AnimationPlayer"));
    search_bar = get_node<LineEdit>(NodePath("VBoxContainer/SearchBar"));
    item_list_container = get_node<VBoxContainer>(NodePath("VBoxContainer/ScrollContainer/ItemListContainer"));

    if (search_bar != nullptr) {
        search_bar->connect("text_changed", Callable(this, "_on_search_changed"));
    } else {
        UtilityFunctions::push_warning("InventoryListUI: no se encontró VBoxContainer/SearchBar");
    }

    if (item_list_container == nullptr) {
        UtilityFunctions::push_warning("InventoryListUI: no se encontró VBoxContainer/ScrollContainer/ItemListContainer");
    }

    if (anim_player == nullptr) {
        UtilityFunctions::push_warning("InventoryListUI: no se encontró AnimationPlayer");
    }

    set_visible(false);
    is_open = false;

    if (inventory != nullptr) {
        _rebuild_list("");
    }
}

void InventoryListUI::set_inventory(Inventory *p_inventory) {
    if (inventory == p_inventory) {
        return;
    }

    if (inventory != nullptr && inventory->is_connected("inventory_changed", Callable(this, "_on_inventory_changed"))) {
        inventory->disconnect("inventory_changed", Callable(this, "_on_inventory_changed"));
    }

    inventory = p_inventory;

    if (inventory != nullptr) {
        inventory->connect("inventory_changed", Callable(this, "_on_inventory_changed"));
        _rebuild_list(search_bar != nullptr ? search_bar->get_text() : String());
    } else {
        _rebuild_list("");
    }
}

Inventory *InventoryListUI::get_inventory() const {
    return inventory;
}

void InventoryListUI::open_ui() {
    if (is_open) {
        return;
    }
    is_open = true;
    set_visible(true);
    set_modulate(Color(1.0f, 1.0f, 1.0f, 1.0f));

    if (anim_player != nullptr && anim_player->has_animation("open")) {
        anim_player->play("open");
    }

    if (search_bar != nullptr) {
        search_bar->clear();
        search_bar->grab_focus();
    }

    _rebuild_list("");
}

void InventoryListUI::close_ui() {
    if (!is_open) {
        return;
    }
    is_open = false;

    if (search_bar != nullptr) {
        search_bar->release_focus();
    }

    if (anim_player != nullptr && anim_player->has_animation("close")) {
        anim_player->play("close");
    } else {
        set_visible(false);
    }
}

void InventoryListUI::toggle_ui() {
    if (is_open) {
        close_ui();
    } else {
        open_ui();
    }
}

bool InventoryListUI::get_is_open() const {
    return is_open;
}

void InventoryListUI::_on_search_changed(const String &p_text) {
    _rebuild_list(p_text);
}

void InventoryListUI::_on_inventory_changed() {
    String current_filter = (search_bar != nullptr) ? search_bar->get_text() : String();
    _rebuild_list(current_filter);
}

void InventoryListUI::_on_use_button_pressed(const String &p_item_id) {
    if (inventory != nullptr) {
        inventory->use_item(p_item_id);
    }
}

void InventoryListUI::_rebuild_list(const String &p_filter) {
    if (item_list_container == nullptr) {
        return;
    }

    for (int i = item_list_container->get_child_count() - 1; i >= 0; --i) {
        Node *child = item_list_container->get_child(i);
        item_list_container->remove_child(child);
        child->queue_free();
    }

    if (inventory == nullptr) {
        return;
    }

    Array entries = inventory->get_filtered_items(p_filter);
    for (int i = 0; i < entries.size(); ++i) {
        Dictionary entry = entries[i];
        Ref<ItemData> item = entry["item"];
        int quantity = entry["quantity"];

        if (item.is_null() || quantity <= 0) {
            continue;
        }

        HBoxContainer *row = memnew(HBoxContainer);
        row->set_h_size_flags(Control::SIZE_EXPAND_FILL);

        TextureRect *icon_rect = memnew(TextureRect);
        icon_rect->set_custom_minimum_size(Vector2(32, 32));
        icon_rect->set_expand_mode(TextureRect::EXPAND_IGNORE_SIZE);
        icon_rect->set_stretch_mode(TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
        if (item->get_icon().is_valid()) {
            icon_rect->set_texture(item->get_icon());
        }
        row->add_child(icon_rect);

        Label *name_label = memnew(Label);
        String title = item->get_display_name().is_empty() ? item->get_item_id() : item->get_display_name();
        name_label->set_text(title + "  x" + String::num_int64(quantity));
        name_label->set_h_size_flags(Control::SIZE_EXPAND_FILL);
        row->add_child(name_label);

        if (item->is_usable()) {
            Button *use_btn = memnew(Button);
            use_btn->set_text("Usar");
            use_btn->set_focus_mode(Control::FOCUS_NONE);
            use_btn->connect("pressed", Callable(this, "_on_use_button_pressed").bind(item->get_item_id()));
            row->add_child(use_btn);
        }

        item_list_container->add_child(row);
    }
}