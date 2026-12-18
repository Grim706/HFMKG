#pragma once

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/variant/string.hpp>

using namespace godot;

class ItemData : public Resource {
    GDCLASS(ItemData, Resource);

public:
    enum ItemType {
        TYPE_CURRENCY = 0,
        TYPE_KEY = 1,
        TYPE_HEAL_POTION = 2,
        TYPE_INVINCIBILITY_POTION = 3,
        TYPE_SPEED_POTION = 4,
        TYPE_KUNAI_AMMO = 5
    };

private:
    String item_id;
    String display_name;
    Ref<Texture2D> icon;
    int max_stack = 99;
    ItemType item_type = TYPE_CURRENCY;
    float effect_value = 0.30f; // 0.30 = 30%
    float duration = 15.0f;     // 15 segundos

protected:
    static void _bind_methods();

public:
    void set_item_id(const String &p_id) { item_id = p_id; }
    String get_item_id() const { return item_id; }

    void set_display_name(const String &p_name) { display_name = p_name; }
    String get_display_name() const { return display_name; }

    void set_icon(const Ref<Texture2D> &p_icon) { icon = p_icon; }
    Ref<Texture2D> get_icon() const { return icon; }

    void set_max_stack(int p_max) { max_stack = p_max > 0 ? p_max : 1; }
    int get_max_stack() const { return max_stack; }

    void set_item_type(ItemType p_type) { item_type = p_type; }
    ItemType get_item_type() const { return item_type; }

    void set_effect_value(float p_val) { effect_value = p_val; }
    float get_effect_value() const { return effect_value; }

    void set_duration(float p_dur) { duration = p_dur; }
    float get_duration() const { return duration; }

    bool is_usable() const {
        return item_type == TYPE_HEAL_POTION ||
               item_type == TYPE_INVINCIBILITY_POTION ||
               item_type == TYPE_SPEED_POTION;
    }
};

VARIANT_ENUM_CAST(ItemData::ItemType);