#include "map_controller.h"

#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void MapController::_bind_methods() {}

void MapController::_ready() {
    UtilityFunctions::print("MapController _ready ejecutado");

    inventory = get_node<Inventory>(NodePath("Inventory"));
    inventory_ui = get_node<InventoryListUI>(NodePath("Inventory/CanvasLayer/InventoryListUI"));
    player = get_node<Player>(NodePath("Player"));

    if (inventory_ui != nullptr && inventory != nullptr) {
        inventory_ui->set_inventory(inventory);
    }

    if (inventory != nullptr && player != nullptr) {
        inventory->connect("item_used", Callable(player, "_on_item_used"));
    }

    if (inventory != nullptr) {
        Ref<ItemData> potion = ResourceLoader::get_singleton()->load("res://Items/pocion_vida.tres");
        if (potion.is_valid()) {
            inventory->add_item(potion, 3);
        }
    }
}

void MapController::_input(const Ref<InputEvent> &p_event) {
    if (p_event.is_null()) {
        return;
    }

    if (p_event->is_action_pressed("toggle_inventory") && !p_event->is_echo()) {
        UtilityFunctions::print("toggle_inventory disparado");
        if (inventory_ui != nullptr) {
            inventory_ui->toggle_ui();
        }
        get_viewport()->set_input_as_handled();
    }
}