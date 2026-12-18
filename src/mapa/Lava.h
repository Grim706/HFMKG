#ifndef Lava_H
#define Lava_H
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "Player/ninja.h"

namespace godot
{
    class Lava : public Area2D
    {
        GDCLASS(Lava, Area2D);
    private:
    
        bool player_in_lava = false;
        bool player_hit = false;
        int daño = 10; // Daño que inflige la lava
        double intervalo_daño = 1.0; // Intervalo de tiempo entre daños
        double tiempo_restante = 0.0; // Tiempo restante para el próximo daño
        Ninja *player = nullptr;

        void apply_damage();
    public:
        static void _bind_methods();
        void _ready() override;
        void _process(double delta) override;
        void _on_body_entered(Node *body);
        void _on_body_exited(Node *body);
};
}

#endif