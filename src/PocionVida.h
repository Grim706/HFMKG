#pragma once

#include "item_data.h"

namespace godot {

class Player;

class PocionVida {
public:
    static bool aplicar(Player *p_player, const Ref<ItemData> &p_item);
};

} // namespace godot
