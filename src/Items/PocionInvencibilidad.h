#pragma once

#include "item_data.h"

namespace godot {

class Player;
class Ninja;

class PocionInvencibilidad {
public:
    static bool aplicar(Player *p_player, const Ref<ItemData> &p_item);
    static bool aplicar(Ninja *p_ninja, const Ref<ItemData> &p_item);
};

} // namespace godot
