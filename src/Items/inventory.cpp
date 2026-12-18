#include "inventory.h"
#include <godot_cpp/core/class_db.hpp>

void Inventory::_bind_methods() {
    ClassDB::bind_method(D_METHOD("add_item", "item", "amount"), &Inventory::add_item, DEFVAL(1));
    ClassDB::bind_method(D_METHOD("remove_item", "item_id", "amount"), &Inventory::remove_item, DEFVAL(1));
    ClassDB::bind_method(D_METHOD("use_item", "item_id"), &Inventory::use_item);
    ClassDB::bind_method(D_METHOD("get_quantity", "item_id"), &Inventory::get_quantity);
    ClassDB::bind_method(D_METHOD("has_item", "item_id", "min_amount"), &Inventory::has_item, DEFVAL(1));
    ClassDB::bind_method(D_METHOD("get_filtered_items", "search"), &Inventory::get_filtered_items, DEFVAL(""));
    ClassDB::bind_method(D_METHOD("clear"), &Inventory::clear);

    ADD_SIGNAL(MethodInfo("inventory_changed"));
    ADD_SIGNAL(MethodInfo("item_used", PropertyInfo(Variant::OBJECT, "item", PROPERTY_HINT_RESOURCE_TYPE, "ItemData")));
}

bool Inventory::add_item(const Ref<ItemData> &p_item, int p_amount) {
    if (p_item.is_null() || p_amount <= 0) {
         UtilityFunctions::print("es nulo");
        return false;
    }

    String id = p_item->get_item_id();
    if (id.is_empty()) {
        UtilityFunctions::print("no tiene id");
        return false;
    }

    if (slots.has(id)) {
        InventorySlot &slot = slots[id];
        if (slot.quantity + p_amount > p_item->get_max_stack()) {
            return false;
        }
        slot.quantity += p_amount;
            UtilityFunctions::print("se aumento el quantity");
        } else {
            if (p_amount > p_item->get_max_stack()) {
                return false;
            }
        InventorySlot new_slot;
        new_slot.item = p_item;
        new_slot.quantity = p_amount;
        slots.insert(id, new_slot);
        UtilityFunctions::print("se agrego un nuevo slot");
    }

    emit_signal("inventory_changed");
    return true;
}

bool Inventory::remove_item(const String &p_item_id, int p_amount) {
    if (p_amount <= 0 || !slots.has(p_item_id)) {
        return false;
    }

    InventorySlot &slot = slots[p_item_id];
    if (slot.quantity < p_amount) {
        return false;
    }

    slot.quantity -= p_amount;
    if (slot.quantity == 0) {
        slots.erase(p_item_id);
    }

    emit_signal("inventory_changed");
    return true;
}

bool Inventory::use_item(const String &p_item_id) {
    if (!slots.has(p_item_id)) {
        return false;
    }

    Ref<ItemData> item = slots[p_item_id].item;
    if (item.is_null() || !item->is_usable()) {
        return false; // Monedas y llaves no se consumen al hacer clic en lista
    }

    if (remove_item(p_item_id, 1)) {
        emit_signal("item_used", item);
        return true;
    }
    return false;
}

int Inventory::get_quantity(const String &p_item_id) const {
    return slots.has(p_item_id) ? slots[p_item_id].quantity : 0;
}

bool Inventory::has_item(const String &p_item_id, int p_min_amount) const {
    return get_quantity(p_item_id) >= p_min_amount;
}

Array Inventory::get_filtered_items(const String &p_search) const {
    Array result;
    String query = p_search.strip_edges();

    for (const KeyValue<String, InventorySlot> &kv : slots) {
        const InventorySlot &slot = kv.value;
        if (slot.item.is_null() || slot.quantity <= 0) {
            continue;
        }

        if (!query.is_empty()) {
            bool match_name = slot.item->get_display_name().findn(query) != -1;
            bool match_id = slot.item->get_item_id().findn(query) != -1;
            if (!match_name && !match_id) {
                continue;
            }
        }

        Dictionary entry;
        entry["item"] = slot.item;
        entry["quantity"] = slot.quantity;
        result.push_back(entry);
    }

    return result;
}

void Inventory::clear() {
    slots.clear();
    emit_signal("inventory_changed");
}