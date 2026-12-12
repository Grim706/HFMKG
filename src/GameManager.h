#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/random_number_generator.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/classes/node.hpp>
#include "Player.h"
#include <vector>

namespace godot {

class GameManager : public Node2D {
    GDCLASS(GameManager, Node2D)

private:
    PackedStringArray lista_mapas;
    int mapa_actual_idx = -1;
    Node2D *contenedor_mapa = nullptr;
    Player *player = nullptr;
    Ref<RandomNumberGenerator> rng;

    static int score;

    std::vector<int> orden_mapas;
    int pos_orden = 0;
    int ultimo_mapa_idx = -1;

void generar_orden_mapas();

protected:
    static void _bind_methods();

public:
    GameManager();
    ~GameManager();

    void _ready() override;
    void CambiarMapa();

    void add_score(int amount);
    int get_score() const;
    void reset_score();
};
};
// namespace godot

#endif