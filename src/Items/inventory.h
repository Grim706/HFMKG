#pragma once

#include "item_data.h"
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/templates/hash_map.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/dictionary.hpp>

using namespace godot;

struct InventorySlot {
    Ref<ItemData> item;
    int quantity = 0;
};

class Inventory : public Node {
    GDCLASS(Inventory, Node);

private:
    HashMap<String, InventorySlot> slots;

protected:
    static void _bind_methods();

public:
    bool add_item(const Ref<ItemData> &p_item, int p_amount = 1);
    bool remove_item(const String &p_item_id, int p_amount = 1);
    bool use_item(const String &p_item_id);
    int get_quantity(const String &p_item_id) const;
    bool has_item(const String &p_item_id, int p_min_amount = 1) const;
    Array get_filtered_items(const String &p_search = "") const;
    void clear();
};