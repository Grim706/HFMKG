#include "PocionVelocidad.h"

#include "Player.h"

namespace godot {

bool PocionVelocidad::aplicar(Player *p_player, const Ref<ItemData> &p_item) {
    if (p_player == nullptr || p_item.is_null() ||
        p_item->get_item_type() != ItemData::TYPE_SPEED_POTION ||
        p_item->get_effect_value() <= 0.0f || p_item->get_duration() <= 0.0f) {
        return false;
    }

    return p_player->aplicar_aumento_velocidad(p_item->get_effect_value(), p_item->get_duration());
}

} // namespace godot
