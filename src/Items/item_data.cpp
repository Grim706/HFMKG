#include "item_data.h"
#include <godot_cpp/core/class_db.hpp>

void ItemData::_bind_methods() {
    BIND_ENUM_CONSTANT(TYPE_CURRENCY);
    BIND_ENUM_CONSTANT(TYPE_KEY);
    BIND_ENUM_CONSTANT(TYPE_HEAL_POTION);
    BIND_ENUM_CONSTANT(TYPE_INVINCIBILITY_POTION);
    BIND_ENUM_CONSTANT(TYPE_SPEED_POTION);
    BIND_ENUM_CONSTANT(TYPE_KUNAI_AMMO);

    ClassDB::bind_method(D_METHOD("set_item_id", "id"), &ItemData::set_item_id);
    ClassDB::bind_method(D_METHOD("get_item_id"), &ItemData::get_item_id);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "item_id"), "set_item_id", "get_item_id");

    ClassDB::bind_method(D_METHOD("set_display_name", "name"), &ItemData::set_display_name);
    ClassDB::bind_method(D_METHOD("get_display_name"), &ItemData::get_display_name);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "display_name"), "set_display_name", "get_display_name");

    ClassDB::bind_method(D_METHOD("set_icon", "icon"), &ItemData::set_icon);
    ClassDB::bind_method(D_METHOD("get_icon"), &ItemData::get_icon);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "icon", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_icon", "get_icon");

    ClassDB::bind_method(D_METHOD("set_max_stack", "max_stack"), &ItemData::set_max_stack);
    ClassDB::bind_method(D_METHOD("get_max_stack"), &ItemData::get_max_stack);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "max_stack"), "set_max_stack", "get_max_stack");

    ClassDB::bind_method(D_METHOD("set_item_type", "type"), &ItemData::set_item_type);
    ClassDB::bind_method(D_METHOD("get_item_type"), &ItemData::get_item_type);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "item_type", PROPERTY_HINT_ENUM, "Currency,Key,Heal Potion,Invincibility Potion,Speed Potion,Kunai Ammo"), "set_item_type", "get_item_type");

    ClassDB::bind_method(D_METHOD("set_effect_value", "value"), &ItemData::set_effect_value);
    ClassDB::bind_method(D_METHOD("get_effect_value"), &ItemData::get_effect_value);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "effect_value"), "set_effect_value", "get_effect_value");

    ClassDB::bind_method(D_METHOD("set_duration", "duration"), &ItemData::set_duration);
    ClassDB::bind_method(D_METHOD("get_duration"), &ItemData::get_duration);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "duration"), "set_duration", "get_duration");

    ClassDB::bind_method(D_METHOD("is_usable"), &ItemData::is_usable);
}