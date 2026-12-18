#include "PocionVida.h"
#include "Player.h"
#include "Player/ninja.h"

#include <cmath>

namespace godot {

bool PocionVida::aplicar(Player *p_player, const Ref<ItemData> &p_item) {
    if (p_player == nullptr || p_item.is_null() ||
        p_item->get_item_type() != ItemData::TYPE_HEAL_POTION) {
        return false;
    }

    const float porcentaje = p_item->get_effect_value();
    if (porcentaje <= 0.0f) {
        return false;
    }

    const int cantidad = static_cast<int>(std::ceil(Player::MAX_HEALTH * porcentaje));
    return p_player->curar(cantidad);
}

bool PocionVida::aplicar(Ninja *p_ninja, const Ref<ItemData> &p_item) {
    if (p_ninja == nullptr || p_item.is_null() ||
        p_item->get_item_type() != ItemData::TYPE_HEAL_POTION) {
        return false;
    }

    const float porcentaje = p_item->get_effect_value();
    if (porcentaje <= 0.0f) {
        return false;
    }

    const int cantidad = static_cast<int>(std::ceil(Ninja::MAX_HEALTH * porcentaje));
    return p_ninja->heal(cantidad);
}

} // namespace godot
