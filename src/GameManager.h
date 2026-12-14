#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/random_number_generator.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/classes/node.hpp>
#include <avltree.hpp>
#include "Player.h"
#include <vector>

namespace godot {

class GameManager : public Node2D {
    GDCLASS(GameManager, Node2D)

public:
    enum class LootType {
        HEART,
        HEALTH_POTION,
        SPEED_POTION,
        INVINCIBILITY_POTION,
        COIN
    };

private:
    PackedStringArray lista_mapas;
    int mapa_actual_idx = -1;
    Node2D *contenedor_mapa = nullptr;
    Player *player = nullptr;
    Ref<RandomNumberGenerator> rng;
    int enemigos_eliminados = 0;

    struct DifficultyProfile {
        int min_kills = 0;
        float enemy_hp_mult = 1.0f;
        float enemy_dmg_mult = 1.0f;

        int weight_heart = 15;
        int weight_health_potion = 20;
        int weight_speed_potion = 20;
        int weight_invincibility_potion = 15;
        int weight_coin = 30;

        bool operator<(const DifficultyProfile &other) const {
            return min_kills < other.min_kills;
        }
        bool operator>(const DifficultyProfile &other) const {
            return min_kills > other.min_kills;
        }
        bool operator==(const DifficultyProfile &other) const {
            return min_kills == other.min_kills;
        }
    };

    Designar::AVLTree<DifficultyProfile> perfiles_dificultad;

    DifficultyProfile obtener_perfil_dificultad() const;
    void setDificultProfile();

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
    void Enemies_defeated();
    LootType sortear_recompensa_cofre();
};
};
// namespace godot

#endif