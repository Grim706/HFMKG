#ifndef MAP_CONTROLLER_H
#define MAP_CONTROLLER_H

#include "inventory.h"
#include "inventory_list_ui.h"
#include "player.h"

#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

class MapController : public Node2D {
    GDCLASS(MapController, Node2D)

private:
    Inventory *inventory = nullptr;
    InventoryListUI *inventory_ui = nullptr;
    Player *player = nullptr;

protected:
    static void _bind_methods();

public:
    MapController() = default;
    ~MapController() override = default;

    void _ready() override;
    void _input(const Ref<InputEvent> &p_event) override;
};

} // namespace godot

#endif // MAP_CONTROLLER_H