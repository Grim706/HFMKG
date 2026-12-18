#include "PocionInvencibilidad.h"
#include "Player.h"
#include "Player/ninja.h"

namespace godot {

bool PocionInvencibilidad::aplicar(Player *p_player, const Ref<ItemData> &p_item) {
    if (p_player == nullptr || p_item.is_null() ||
        p_item->get_item_type() != ItemData::TYPE_INVINCIBILITY_POTION ||
        p_item->get_duration() <= 0.0f) {
        return false;
    }

    return p_player->aplicar_invencibilidad(p_item->get_duration());
}

bool PocionInvencibilidad::aplicar(Ninja *p_ninja, const Ref<ItemData> &p_item) {
    if (p_ninja == nullptr || p_item.is_null() ||
        p_item->get_item_type() != ItemData::TYPE_INVINCIBILITY_POTION ||
        p_item->get_duration() <= 0.0f) {
        return false;
    }

    return p_ninja->aplicar_invencibilidad(p_item->get_duration());
}

} // namespace godot
