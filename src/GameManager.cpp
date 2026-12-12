#include "GameManager.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "Player.h"
#include "GameManager.h"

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
}

GameManager::~GameManager() {}

void GameManager::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    rng->randomize();

    // Agrega aquí las rutas exactas de todos tus mapas
    lista_mapas.push_back("res://Scenes/mapa.tscn");
    lista_mapas.push_back("res://Scenes/mapa_2.tscn");
    lista_mapas.push_back("res://Scenes/mapa_3.tscn");
    lista_mapas.push_back("res://Scenes/mapa_4.tscn");
    lista_mapas.push_back("res://Scenes/mapa_5.tscn");
    lista_mapas.push_back("res://Scenes/mapa_6.tscn");
    lista_mapas.push_back("res://Scenes/mapa_7.tscn");
    lista_mapas.push_back("res://Scenes/mapa_8.tscn");
                   

    contenedor_mapa = get_node<Node2D>(NodePath("ContenedorMapa"));
    player = get_node<Player>(NodePath("Player"));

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
