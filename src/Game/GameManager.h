#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/random_number_generator.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/classes/node.hpp>
#include <avltree.hpp>
#include <array.hpp>
#include <godot_cpp/classes/texture_rect.hpp>
#include <godot_cpp/classes/canvas_layer.hpp>

namespace godot {

class GameManager : public Node2D {
    GDCLASS(GameManager, Node2D)

public:
    enum class LootType {
        HEALTH_POTION,
        SPEED_POTION,
        INVINCIBILITY_POTION,
        KUNAI_AMMO,
        NOTHING
    };

private:
    PackedStringArray lista_mapas;
    int mapa_actual_idx = -1;
    Node2D *contenedor_mapa = nullptr;
    Node2D *player = nullptr;
    Ref<RandomNumberGenerator> rng;
    int enemigos_eliminados = 0;
    bool actores_mapa_generados = false;

    int mapas_completados = 0;

    // Modificadores acumulados por cartas ganadas
    float extra_hp_mult_cartas = 0.0f;
    float extra_dmg_mult_cartas = 0.0f;
    bool boss_sorpresa_pendiente = false;
    bool bomb_level_pendiente = false;

    // Referencias UI de las cartas
    CanvasLayer *cards_layer_root = nullptr;
    Control *card_ui_root = nullptr;
    AudioStreamPlayer *difficulty_selection_sfx = nullptr;
    bool difficulty_selection_sfx_active = false;
    TextureRect *card_boss = nullptr;
    TextureRect *card_damage = nullptr;
    TextureRect *card_health = nullptr;
    TextureRect *card_half_health = nullptr;
    TextureRect *card_bomb_level = nullptr;
    int carta_elegida_idx = -1; // 0 = Boss, 1 = Damage, 2 = Health, 3 = Half Health, 4 = Bomb Level

    struct DifficultyProfile {
        int min_kills = 0;
        float enemy_hp_mult = 1.0f;
        float enemy_dmg_mult = 1.0f;

        int weight_health_potion = 20;
        int weight_speed_potion = 20;
        int weight_invincibility_potion = 15;
        int weight_kunai_ammo = 10;
        int weight_nothing = 30;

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
    void aplicar_dificultad_mapa_actual();
    void generar_enemigos_mapa(Node *mapa, bool bomb_level = false);
    bool generar_boss_mapa(Node *mapa);
    bool mapa_permite_boss() const;
    void actualizar_cursor_carta(int idx);
    void finalizar_sorteo_cartas();
    void reiniciar_sonido_seleccion_dificultad();

    static int score;

    Designar::DynArray<int> orden_mapas;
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
    void mostrar_y_sortear_cartas();
    void cerrar_panel_cartas();
};
};
// namespace godot

#endif