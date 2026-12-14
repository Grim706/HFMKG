#include "GameManager.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "Player.h"
#include "GameManager.h"
#include "inventory.h"
#include "inventory_list_ui.h"

using namespace godot;
int GameManager::score = 0;

void GameManager::_bind_methods() {
    ClassDB::bind_method(D_METHOD("CambiarMapa"), &GameManager::CambiarMapa);

    ClassDB::bind_method(D_METHOD("add_score", "amount"), &GameManager::add_score);
    ClassDB::bind_method(D_METHOD("get_score"), &GameManager::get_score);
    ClassDB::bind_method(D_METHOD("reset_score"), &GameManager::reset_score);
}

GameManager::GameManager() {
    rng.instantiate();
    setDificultProfile();
}

GameManager::~GameManager() {}

void GameManager::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    rng->randomize();

    // Agrega aquí las rutas exactas de todos tus mapas
    lista_mapas.push_back("res://Scenes/mapas/mapa.tscn");
    lista_mapas.push_back("res://Scenes/mapas/mapa_2.tscn");
    lista_mapas.push_back("res://Scenes/mapas/mapa_3.tscn");
    lista_mapas.push_back("res://Scenes/mapas/mapa_4.tscn");
    lista_mapas.push_back("res://Scenes/mapas/mapa_5.tscn");
    lista_mapas.push_back("res://Scenes/mapas/mapa_6.tscn");
    lista_mapas.push_back("res://Scenes/mapas/mapa_7.tscn");
    lista_mapas.push_back("res://Scenes/mapas/mapa_8.tscn");
                   

    contenedor_mapa = get_node<Node2D>(NodePath("ContenedorMapa"));
    player = get_node<Player>(NodePath("Player"));
    Inventory *inventory = get_node<Inventory>(NodePath("Inventory"));
    InventoryListUI *inventory_ui = get_node<InventoryListUI>(NodePath("InventoryListUI"));
    if (inventory_ui != nullptr && inventory != nullptr) {
        inventory_ui->set_inventory(inventory);
    }

    // Al iniciar el juego, carga un mapa aleatorio
    generar_orden_mapas();
    CambiarMapa(); // Carga el primer mapa de ese orden fijo
}

void GameManager::CambiarMapa() {
    //UtilityFunctions::print("Cambiando mapa...");

    if (lista_mapas.is_empty() || contenedor_mapa == nullptr) {
        return;
    }
    if (orden_mapas.empty() || pos_orden >= (int)orden_mapas.size()) {
        generar_orden_mapas();
    }
    mapa_actual_idx = orden_mapas[pos_orden];
    pos_orden++;
    ultimo_mapa_idx = mapa_actual_idx;
    // Elegir un índice aleatorio distinto al mapa actual (si hay más de 1 mapa)
   // 1. Eliminar el mapa anterior si existe
    TypedArray<Node> hijos = contenedor_mapa->get_children();
    for (int i = 0; i < hijos.size(); i++) {
        Node *hijo = Object::cast_to<Node>(hijos[i]);
        if (hijo != nullptr && !hijo->is_queued_for_deletion()) {
            contenedor_mapa->remove_child(hijo);
            hijo->queue_free();
        }
    }

    // 2. Instanciar el nuevo mapa
    Ref<PackedScene> escena_mapa = ResourceLoader::get_singleton()->load(lista_mapas[mapa_actual_idx]);
    if (!escena_mapa.is_valid()) {
        //UtilityFunctions::print("No se pudo cargar el mapa: ", lista_mapas[mapa_actual_idx]);
        return;
    }

    Node *nuevo_mapa = escena_mapa->instantiate();
    if (nuevo_mapa == nullptr) {
        //UtilityFunctions::print("No se pudo instanciar el mapa: ", lista_mapas[mapa_actual_idx]);
        return;
    }

    contenedor_mapa->add_child(nuevo_mapa);

    // 3. Mover al Player al Marker2D llamado "SpawnPoint" dentro del nuevo mapa
    if (player != nullptr) {
        Vector2 escala_mapa = Vector2(1.0f, 1.0f);

        String ruta_mapa = lista_mapas[mapa_actual_idx];
        if (ruta_mapa.contains("mapa_2")) {
            escala_mapa = Vector2(1.0f, 1.0f); // Ajusta al valor que necesites
        }else UtilityFunctions::print("Mapa actual: ", ruta_mapa, " no requiere ajuste de escala.");
        
        player->set_deferred("scale", escala_mapa);

        Node2D *spawn = Object::cast_to<Node2D>(nuevo_mapa->find_child("SpawnPoint", true, false));
        if (spawn != nullptr) {
            player->set_global_position(spawn->get_global_position());
        } else {
            player->set_global_position(Vector2(0, 0));
        }
        player->set_velocity(Vector2(0, 0));

        // 4. Recalcular los límites de la cámara para este nuevo mapa
        player->AjustarCamara();
    }
}
void GameManager::generar_orden_mapas() {
    orden_mapas.clear();
    int total = lista_mapas.size();
    if (total <= 0) {
        pos_orden = 0;
        return;
    }

    for (int i = 0; i < total; i++) {
        orden_mapas.push_back(i);
    }

    if (rng.is_null()) {
        rng.instantiate();
        rng->randomize();
    }

    // Mezcla Fisher-Yates usando RandomNumberGenerator de Godot
    for (int i = total - 1; i > 0; i--) {
        int j = rng->randi_range(0, i);
        int temp = orden_mapas[i];
        orden_mapas[i] = orden_mapas[j];
        orden_mapas[j] = temp;
    }

    // Evitar que el primero del nuevo ciclo sea idéntico al último mapa jugado
    if (total > 1 && ultimo_mapa_idx != -1 && orden_mapas[0] == ultimo_mapa_idx) {
        int swap_idx = rng->randi_range(1, total - 1);
        int temp = orden_mapas[0];
        orden_mapas[0] = orden_mapas[swap_idx];
        orden_mapas[swap_idx] = temp;
    }

    pos_orden = 0;

    // Depuración opcional para ver el orden fijo generado
    String debug_str = "Nuevo orden de mapas: ";
    for (int i = 0; i < (int)orden_mapas.size(); i++) {
        debug_str += String::num_int64(orden_mapas[i]);
        if (i < (int)orden_mapas.size() - 1) {
            debug_str += " -> ";
        }
    }
  //  UtilityFunctions::print(debug_str);
}
void GameManager::add_score(int amount) {
    score += amount;
}

int GameManager::get_score() const {
    return score;
}

void GameManager::reset_score() {
    score = 0;
}
void GameManager::Enemies_defeated() {
    enemigos_eliminados++;
}
void GameManager::setDificultProfile()
{
    DifficultyProfile p0;
    p0.min_kills = 0;
    p0.enemy_hp_mult = 1.0f;
    p0.enemy_dmg_mult = 1.0f;
    p0.weight_heart = 15;
    p0.weight_health_potion = 20;
    p0.weight_speed_potion = 18;
    p0.weight_invincibility_potion = 15;
    p0.weight_coin = 30;


    DifficultyProfile p5;
    p5.min_kills = 5;
    p5.enemy_hp_mult = 1.2f;
    p5.enemy_dmg_mult = 1.15f;
    p5.weight_heart = 12;
    p5.weight_health_potion = 15;
    p5.weight_speed_potion = 13;
    p5.weight_invincibility_potion = 10;
    p5.weight_coin = 48;

    DifficultyProfile p1;
    p1.min_kills = 10;
    p1.enemy_hp_mult = 1.8f;
    p1.enemy_dmg_mult = 1.5f;
    p1.weight_heart = 9;
    p1.weight_health_potion = 13;
    p1.weight_speed_potion = 11;
    p1.weight_invincibility_potion = 9;
    p1.weight_coin = 50;


    perfiles_dificultad.insert(p0);
    perfiles_dificultad.insert(p5);
    perfiles_dificultad.insert(p1);
}

GameManager::LootType GameManager::sortear_recompensa_cofre() {
    DifficultyProfile perfil = obtener_perfil_dificultad();

    int w_heart = perfil.weight_heart;
    int w_hp_pot = perfil.weight_health_potion;
    int w_spd_pot = perfil.weight_speed_potion;
    int w_inv_pot = perfil.weight_invincibility_potion;
    int w_coin = perfil.weight_coin;

    // Si el jugador tiene poca vida (ej. <= 30%), aumenta la probabilidad de corazón
    if (player != nullptr) {
        float ratio_vida = static_cast<float>(player->get_health()) / 100.0;
        if (ratio_vida <= 0.30f) {
            w_heart += 35;
            w_coin = Math::max(0, w_coin - 20);
        }
    }

    int total = w_heart + w_hp_pot + w_spd_pot + w_inv_pot + w_coin;
    if (total <= 0) {
        return LootType::COIN;
    }

    if (rng.is_null()) {
        rng.instantiate();
        rng->randomize();
    }

    int roll = rng->randi_range(0, total - 1);

    if (roll < w_heart) return LootType::HEART;
    roll -= w_heart;
    if (roll < w_hp_pot) return LootType::HEALTH_POTION;
    roll -= w_hp_pot;
    if (roll < w_spd_pot) return LootType::SPEED_POTION;
    roll -= w_spd_pot;
    if (roll < w_inv_pot) return LootType::INVINCIBILITY_POTION;

    return LootType::COIN;
}

GameManager::DifficultyProfile GameManager::obtener_perfil_dificultad() const {
    DifficultyProfile mejor_perfil;

    for (const DifficultyProfile &perfil : perfiles_dificultad) {
        if (perfil.min_kills > enemigos_eliminados) {
            break;
        }
        mejor_perfil = perfil;
    }

    return mejor_perfil;
}