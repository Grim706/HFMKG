#include "GameManager.h"
#include "../Player/ninja.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "GameManager.h"
#include "inventory.h"
#include "inventory_list_ui.h"
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/scene_tree_timer.hpp>
#include <godot_cpp/classes/tween.hpp>
#include <godot_cpp/classes/property_tweener.hpp>
#include <godot_cpp/classes/callback_tweener.hpp>
#include <godot_cpp/classes/audio_server.hpp>
#include <godot_cpp/classes/config_file.hpp>
#include <godot_cpp/core/math.hpp>
#include <algorithm>

using namespace godot;
int GameManager::score = 0;

namespace {
void apply_saved_audio_settings() {
    Ref<ConfigFile> config;
    config.instantiate();

    double master_volume = 1.0;
    double music_volume = 1.0;
    double sfx_volume = 1.0;

    if (config->load("user://settings.cfg") == OK) {
        master_volume = config->get_value("audio", "master", 1.0);
        music_volume = config->get_value("audio", "music", 1.0);
        sfx_volume = config->get_value("audio", "sfx", 1.0);
    }

    AudioServer *audio = AudioServer::get_singleton();
    if (!audio) {
        return;
    }

    const char *bus_names[] = {"Master", "Music", "SFX"};
    const double volumes[] = {master_volume, music_volume, sfx_volume};

    for (int i = 0; i < 3; ++i) {
        const int bus_index = audio->get_bus_index(StringName(bus_names[i]));
        if (bus_index < 0) {
            continue;
        }
        if (volumes[i] <= 0.0001) {
            audio->set_bus_mute(bus_index, true);
        } else {
            audio->set_bus_mute(bus_index, false);
            audio->set_bus_volume_db(bus_index, Math::linear_to_db(volumes[i]));
        }
    }
}
}

void GameManager::_bind_methods() {
    ClassDB::bind_method(D_METHOD("CambiarMapa"), &GameManager::CambiarMapa);

    ClassDB::bind_method(D_METHOD("add_score", "amount"), &GameManager::add_score);
    ClassDB::bind_method(D_METHOD("get_score"), &GameManager::get_score);
    ClassDB::bind_method(D_METHOD("reset_score"), &GameManager::reset_score);
    ClassDB::bind_method(D_METHOD("cerrar_panel_cartas"), &GameManager::cerrar_panel_cartas);
    ClassDB::bind_method(D_METHOD("actualizar_cursor_carta", "idx"), &GameManager::actualizar_cursor_carta);
    ClassDB::bind_method(D_METHOD("finalizar_sorteo_cartas"), &GameManager::finalizar_sorteo_cartas);
    ClassDB::bind_method(
        D_METHOD("reiniciar_sonido_seleccion_dificultad"),
        &GameManager::reiniciar_sonido_seleccion_dificultad
    );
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

    apply_saved_audio_settings();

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
    lista_mapas.push_back("res://Scenes/mapas/mapa_9.tscn");
    UtilityFunctions::print("GameManager: Lista de mapas cargada con ", lista_mapas.size(), " mapas.");

    cards_layer_root = Object::cast_to<CanvasLayer>(get_node_or_null(NodePath("Cards")));
    card_ui_root = Object::cast_to<Control>(get_node_or_null(NodePath("Cards/Control")));
    difficulty_selection_sfx = Object::cast_to<AudioStreamPlayer>(
        get_node_or_null(NodePath("Cards/SelectionSfx"))
    );
    if (difficulty_selection_sfx != nullptr) {
        difficulty_selection_sfx->set_process_mode(Node::PROCESS_MODE_ALWAYS);
        const Callable sound_finished(this, "reiniciar_sonido_seleccion_dificultad");
        if (!difficulty_selection_sfx->is_connected("finished", sound_finished)) {
            difficulty_selection_sfx->connect("finished", sound_finished);
        }
    }
    card_boss = Object::cast_to<TextureRect>(
        get_node_or_null(NodePath("Cards/Control/HBoxContainer/BOSS FIHT"))
    );
    card_damage = Object::cast_to<TextureRect>(
        get_node_or_null(NodePath("Cards/Control/HBoxContainer/MORE_DAMAGE"))
    );
    card_health = Object::cast_to<TextureRect>(
        get_node_or_null(NodePath("Cards/Control/HBoxContainer/TextureRect"))
    );
    card_half_health = Object::cast_to<TextureRect>(
        get_node_or_null(NodePath("Cards/Control/HBoxContainer/HALF HEALTH"))
    );
    card_bomb_level = Object::cast_to<TextureRect>(
        get_node_or_null(NodePath("Cards/Control/HBoxContainer/BOMB LEVEL"))
    );
    if (cards_layer_root != nullptr) {
        cards_layer_root->set_visible(false);
    }
    if (card_ui_root != nullptr) {
        card_ui_root->set_visible(false);
    }
                   

    contenedor_mapa = get_node<Node2D>(NodePath("ContenedorMapa"));
    player = Object::cast_to<Node2D>(get_node_or_null(NodePath("Player")));
    Inventory *inventory = player != nullptr
        ? Object::cast_to<Inventory>(player->find_child("Inventory", true, false))
        : nullptr;
    InventoryListUI *inventory_ui = player != nullptr
        ? Object::cast_to<InventoryListUI>(player->find_child("InventoryListUI", true, false))
        : nullptr;
    if (inventory_ui != nullptr && inventory != nullptr) {
        inventory_ui->set_inventory(inventory);
    }else UtilityFunctions::print("es null");

    // Al iniciar el juego, carga un mapa aleatorio
    generar_orden_mapas();
    CambiarMapa(); // Carga el primer mapa de ese orden fijo
}

void GameManager::CambiarMapa() {
    //UtilityFunctions::print("Cambiando mapa...");

    if (lista_mapas.is_empty() || contenedor_mapa == nullptr) {
        return;
    }
    if (orden_mapas.is_empty() || pos_orden >= (int)orden_mapas.size()) {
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
    actores_mapa_generados = false;
    boss_sorpresa_pendiente = false;
    bomb_level_pendiente = false;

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
        player->call("set_velocity", Vector2(0, 0));

        if (player->has_method("adjust_camera")) {
            player->call("adjust_camera");
        } else if (player->has_method("AjustarCamara")) {
            player->call("AjustarCamara");
        }
    }
    mapas_completados++;

// Cada 3 mapas completados (mapa 4, 7, 10...), dispara el sorteo de cartas
   // if (mapas_completados > 1 && (mapas_completados - 1) % 3 == 0)
    if (mapas_completados > 1 && (mapas_completados - 1) % 3 == 0) {
        if (cards_layer_root != nullptr && card_ui_root != nullptr && rng.is_valid()) {
            mostrar_y_sortear_cartas();
        } else {
            generar_enemigos_mapa(nuevo_mapa);
            actores_mapa_generados = true;
            aplicar_dificultad_mapa_actual();
        }
    } else {
        generar_enemigos_mapa(nuevo_mapa);
        actores_mapa_generados = true;
        aplicar_dificultad_mapa_actual();
    }
}

void GameManager::mostrar_y_sortear_cartas() {
    if (cards_layer_root == nullptr || card_ui_root == nullptr || rng.is_null()) {
        return;
    }
    /*carta_elegida_idx = boss_permitido
    ? rng->randi_range(0, 4)
    : rng->randi_range(1, 4);*/

    // 0 = BOSS FIGHT, 1 = MORE DAMAGE, 2 = MORE HEALTH, 3 = HALF HEALTH, 4 = BOMB LEVEL
    const bool boss_permitido = mapa_permite_boss();
   carta_elegida_idx = boss_permitido
    ? rng->randi_range(0, 4)
    : rng->randi_range(1, 4);

    if (carta_elegida_idx == 3 && player != nullptr) {
        const int health = int(player->call("get_health"));
        if (health < Ninja::MAX_HEALTH / 2) {
            Designar::DynArray<int> cartas_disponibles;
            const int primera_carta = boss_permitido ? 0 : 1;
            for (int idx = primera_carta; idx <= 4; ++idx) {
                if (idx != 3) {
                    cartas_disponibles.append(idx);
                }
            }
            carta_elegida_idx = cartas_disponibles[
                rng->randi_range(0, static_cast<int>(cartas_disponibles.size()) - 1)
            ];
            UtilityFunctions::print(
                "HALF HEALTH omitida: vida por debajo de la mitad. Se eligió otra carta."
            );
        }
    }

    actualizar_cursor_carta(-1);
    card_ui_root->set_modulate(Color(1.0f, 1.0f, 1.0f, 0.0f));
    cards_layer_root->set_visible(true);
    card_ui_root->set_visible(true);
    difficulty_selection_sfx_active = difficulty_selection_sfx != nullptr;
    if (difficulty_selection_sfx_active) {
        difficulty_selection_sfx->play();
    }
    Ref<Tween> tween = create_tween();
    if (tween.is_valid()) {
        tween->set_pause_mode(Tween::TWEEN_PAUSE_PROCESS);
        tween->tween_property(card_ui_root, "modulate:a", 1.0, 0.4)
             ->set_trans(Tween::TRANS_SINE)
             ->set_ease(Tween::EASE_OUT);

        const int cursor_inicial = rng->randi_range(0, 4);
        const int pasos = 10 + (carta_elegida_idx - cursor_inicial + 1 + 5) % 5;
        for (int i = 0; i < pasos; ++i) {
            const int cursor_idx = (cursor_inicial + i) % 5;
            tween->tween_interval(0.06 + 0.02 * i);
            tween->tween_callback(Callable(this, "actualizar_cursor_carta").bind(cursor_idx));
        }

        tween->tween_interval(0.45);
        tween->tween_callback(Callable(this, "finalizar_sorteo_cartas"));
    } else {
        card_ui_root->set_modulate(Color(1.0f, 1.0f, 1.0f, 1.0f));
        actualizar_cursor_carta(carta_elegida_idx);
        get_tree()->set_pause(true);
        finalizar_sorteo_cartas();
    }
    if (tween.is_valid()) {
        get_tree()->set_pause(true);
    }
}

void GameManager::actualizar_cursor_carta(int idx) {
    const Color apagado(0.45f, 0.45f, 0.45f, 1.0f);
    const Color resaltado(1.15f, 1.15f, 1.15f, 1.0f);

    if (card_boss != nullptr) {
        card_boss->set_modulate(idx == 0 ? resaltado : apagado);
    }
    if (card_damage != nullptr) {
        card_damage->set_modulate(idx == 1 ? resaltado : apagado);
    }
    if (card_health != nullptr) {
        card_health->set_modulate(idx == 2 ? resaltado : apagado);
    }
    if (card_half_health != nullptr) {
        card_half_health->set_modulate(idx == 3 ? resaltado : apagado);
    }
    if (card_bomb_level != nullptr) {
        card_bomb_level->set_modulate(idx == 4 ? resaltado : apagado);
    }
}

void GameManager::finalizar_sorteo_cartas() {
    difficulty_selection_sfx_active = false;
    if (difficulty_selection_sfx != nullptr) {
        difficulty_selection_sfx->stop();
    }

    actualizar_cursor_carta(carta_elegida_idx);

    // Consultar el perfil actual del jugador en el árbol AVL de DeSiGNAR
    DifficultyProfile perfil = obtener_perfil_dificultad();

    switch (carta_elegida_idx) {
        case 0: // BOSS FIGHT
            if (mapa_permite_boss()) {
                boss_sorpresa_pendiente = true;
                UtilityFunctions::print("Carta elegida: BOSS FIGHT!");
            } else {
                boss_sorpresa_pendiente = false;
                UtilityFunctions::push_warning("Este mapa no permite la aparición del boss.");
            }
            break;

        case 1: // MORE DAMAGE
            extra_dmg_mult_cartas += perfil.enemy_dmg_mult;
            UtilityFunctions::print("Carta elegida: MORE DAMAGE (+", perfil.enemy_dmg_mult, ")");
            break;

        case 2: // MORE HEALTH
            extra_hp_mult_cartas += perfil.enemy_hp_mult;
            UtilityFunctions::print("Carta elegida: MORE HEALTH (+", perfil.enemy_hp_mult, ")");
            break;

        case 3: { // HALF HEALTH
            if (player == nullptr) {
                UtilityFunctions::push_error("No se pudo aplicar HALF HEALTH: el jugador no está disponible.");
                break;
            }
            const int health = int(player->call("get_health"));
            if (health <= 1) {
                player->call("damage_player", health);
            } else {
                player->call("set_health", health / 2);
            }
            UtilityFunctions::print("Carta elegida: HALF HEALTH");
            break;
        }

        case 4: // BOMB LEVEL
            bomb_level_pendiente = true;
            boss_sorpresa_pendiente = false;
            UtilityFunctions::print("Carta elegida: BOMB LEVEL");
            break;
    }

    // Mantener visible la carta ganadora antes de reanudar el juego.
    Ref<SceneTreeTimer> timer = get_tree()->create_timer(1.5, true);
    timer->connect("timeout", Callable(this, "cerrar_panel_cartas"));
}

void GameManager::reiniciar_sonido_seleccion_dificultad() {
    if (difficulty_selection_sfx_active && difficulty_selection_sfx != nullptr) {
        difficulty_selection_sfx->play();
    }
}

void GameManager::cerrar_panel_cartas() {
    if (cards_layer_root != nullptr) {
        cards_layer_root->set_visible(false);
    }
    if (card_ui_root != nullptr) {
        card_ui_root->set_visible(false);
    }
    get_tree()->set_pause(false);

    if (!actores_mapa_generados && contenedor_mapa != nullptr) {
        TypedArray<Node> maps = contenedor_mapa->get_children();
        Node *mapa_actual = maps.is_empty() ? nullptr : Object::cast_to<Node>(maps[0]);
        if (boss_sorpresa_pendiente && mapa_actual != nullptr && mapa_permite_boss()) {
            generar_boss_mapa(mapa_actual);
            boss_sorpresa_pendiente = false;
            bomb_level_pendiente = false;
        } else if (bomb_level_pendiente && mapa_actual != nullptr) {
            generar_enemigos_mapa(mapa_actual, true);
            bomb_level_pendiente = false;
        } else if (mapa_actual != nullptr) {
            boss_sorpresa_pendiente = false;
            generar_enemigos_mapa(mapa_actual);
        }
        actores_mapa_generados = true;
    }

    aplicar_dificultad_mapa_actual();
}

void GameManager::generar_enemigos_mapa(Node *mapa, bool bomb_level) {
    if (mapa == nullptr || rng.is_null()) {
        return;
    }

    TypedArray<Node> spawn_points = mapa->find_children("EnemySpawnPoint*", "Marker2D", true, false);
    if (spawn_points.is_empty()) {
        UtilityFunctions::push_warning("El mapa no contiene marcadores EnemySpawnPoint.");
        return;
    }

    Designar::DynArray<Ref<PackedScene>> enemy_scenes;
    if (bomb_level) {
        const String path = "res://Scenes/Enemies/bomb_enemy.tscn";
        Ref<PackedScene> scene = ResourceLoader::get_singleton()->load(path);
        if (scene.is_valid()) {
            enemy_scenes.append(scene);
        } else {
            UtilityFunctions::push_error("No se pudo cargar la escena de enemigo: ", path);
        }
    } else {
        UtilityFunctions::push_error("se llego hasta aca ");
        const String enemy_scene_paths[] = {
            "res://Scenes/Enemies/bandido.tscn",
            "res://Scenes/Enemies/undead.tscn",
            "res://Scenes/Enemies/skeleton.tscn",
            "res://Scenes/Enemies/bomb_enemy.tscn"
        };
        for (const String &path : enemy_scene_paths) {
            Ref<PackedScene> scene = ResourceLoader::get_singleton()->load(path);
            if (scene.is_valid()) {
                enemy_scenes.append(scene);
            } else {
                UtilityFunctions::push_error("No se pudo cargar la escena de enemigo: ", path);
            }
        }
    }
    if (enemy_scenes.is_empty()) {
        UtilityFunctions::push_error("No hay escenas de enemigos disponibles para instanciar.");
        return;
    }

    for (int i = 0; i < spawn_points.size(); i++) {
        Node2D *spawn = Object::cast_to<Node2D>(spawn_points[i]);
        if (spawn == nullptr) {
            continue;
        }

        const int scene_index = rng->randi_range(0, static_cast<int>(enemy_scenes.size()) - 1);
        Node *instance = enemy_scenes[scene_index]->instantiate();
        Node2D *enemy = Object::cast_to<Node2D>(instance);
        if (enemy == nullptr) {
            if (instance != nullptr) {
                instance->queue_free();
            }
            UtilityFunctions::push_error("La escena de enemigo debe tener un nodo raiz Node2D.");
            continue;
        }

        enemy->set_name(spawn->get_name());
        mapa->add_child(enemy);
        enemy->set_global_position(spawn->get_global_position());
    }
}

bool GameManager::generar_boss_mapa(Node *mapa) {
    if (mapa == nullptr || !mapa_permite_boss()) {
        return false;
    }

    Node2D *spawn = Object::cast_to<Node2D>(
        mapa->find_child("BossSpawnPoint", true, false)
    );
    if (spawn == nullptr) {
        UtilityFunctions::push_error("El mapa actual no contiene un nodo BossSpawnPoint.");
        return false;
    }

    Ref<PackedScene> boss_scene = ResourceLoader::get_singleton()->load(
        "res://Scenes/Enemies/boss_base.tscn"
    );
    if (!boss_scene.is_valid()) {
        UtilityFunctions::push_error("No se pudo cargar res://Scenes/Enemies/boss_base.tscn.");
        return false;
    }

    Node *instance = boss_scene->instantiate();
    Node2D *boss = Object::cast_to<Node2D>(instance);
    if (boss == nullptr) {
        if (instance != nullptr) {
            instance->queue_free();
        }
        UtilityFunctions::push_error("La escena del boss debe tener un nodo raiz Node2D.");
        return false;
    }

    mapa->add_child(boss);
    boss->set_global_position(spawn->get_global_position());
    return true;
}

bool GameManager::mapa_permite_boss() const {
    if (mapa_actual_idx < 0 || mapa_actual_idx >= lista_mapas.size()) {
        return false;
    }

    const String current_map = lista_mapas[mapa_actual_idx];
    return current_map != "res://Scenes/mapas/mapa_3.tscn" &&
        current_map != "res://Scenes/mapas/mapa_6.tscn";
}

void GameManager::aplicar_dificultad_mapa_actual() {
    if (contenedor_mapa == nullptr) {
        return;
    }

    auto contains_boss = [](auto &&self, Node *node) -> bool {
        if (node == nullptr) {
            return false;
        }
        if (node->is_in_group("boss")) {
            return true;
        }

        TypedArray<Node> children = node->get_children();
        for (int i = 0; i < children.size(); ++i) {
            Node *child = Object::cast_to<Node>(children[i]);
            if (self(self, child)) {
                return true;
            }
        }
        return false;
    };

    if (boss_sorpresa_pendiente) {
        if (contains_boss(contains_boss, contenedor_mapa)) {
            boss_sorpresa_pendiente = false;
        } else {
            Ref<PackedScene> boss_scene = ResourceLoader::get_singleton()->load("res://Scenes/Enemies/boss_base.tscn");
            if (!boss_scene.is_valid()) {
                UtilityFunctions::push_error("No se pudo cargar res://Scenes/boss_base.tscn para la carta BOSS.");
            } else {
                Node *boss_instance = boss_scene->instantiate();
                Node2D *boss = Object::cast_to<Node2D>(boss_instance);
                if (boss == nullptr) {
                    if (boss_instance != nullptr) {
                        boss_instance->queue_free();
                    }
                    UtilityFunctions::push_error("La escena del jefe no instancia un Node2D.");
                } else {
                    contenedor_mapa->add_child(boss);

                    Node2D *spawn = Object::cast_to<Node2D>(
                        contenedor_mapa->find_child("BossSpawnPoint", true, false)
                    );
                    if (spawn != nullptr) {
                        boss->set_global_position(spawn->get_global_position());
                    } else if (player != nullptr) {
                        boss->set_global_position(player->get_global_position() + Vector2(250.0, 0.0));
                    } else {
                        boss->set_global_position(contenedor_mapa->get_global_position());
                    }
                    boss_sorpresa_pendiente = false;
                }
            }
        }
    }

    const DifficultyProfile perfil = obtener_perfil_dificultad();
    const float hp_multiplier = std::max(0.1f, perfil.enemy_hp_mult + extra_hp_mult_cartas);
    const float damage_multiplier = std::max(0.1f, perfil.enemy_dmg_mult + extra_dmg_mult_cartas);

    auto apply_to_enemies = [hp_multiplier, damage_multiplier](auto &&self, Node *node) -> void {
        if (node == nullptr) {
            return;
        }
        if (node->is_in_group("enemy")) {
            if (node->has_method("aplicar_multiplicadores_dificultad")) {
                node->call("aplicar_multiplicadores_dificultad", hp_multiplier, damage_multiplier);
                UtilityFunctions::print(
                    node->is_in_group("boss") ? "Multiplicadores aplicados al jefe " :
                                                "Multiplicadores aplicados al enemigo ",
                    node->get_path(), ": vida x", hp_multiplier, ", dano x", damage_multiplier
                );
            } else {
                UtilityFunctions::push_warning(
                    "El nodo '", node->get_path(), "' (tipo: ", node->get_class(),
                    ") no implementa aplicar_multiplicadores_dificultad."
                );
            }
        }

        TypedArray<Node> children = node->get_children();
        for (int i = 0; i < children.size(); ++i) {
            self(self, Object::cast_to<Node>(children[i]));
        }
    };
    apply_to_enemies(apply_to_enemies, contenedor_mapa);
}

void GameManager::generar_orden_mapas() {
    orden_mapas.clear();
    int total = lista_mapas.size();
    if (total <= 0) {
        pos_orden = 0;
        return;
    }

    for (int i = 0; i < total; i++) {
        orden_mapas.append(i);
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
    p0.weight_health_potion = 20;
    p0.weight_speed_potion = 18;
    p0.weight_invincibility_potion = 15;
    p0.weight_kunai_ammo = 10;
    p0.weight_nothing = 30;

    DifficultyProfile p1;
    p1.min_kills = 5;
    p1.enemy_hp_mult = 2.0f;
    p1.enemy_dmg_mult = 2.5f;
    p1.weight_health_potion = 15;
    p1.weight_speed_potion = 13;
    p1.weight_invincibility_potion = 10;
    p1.weight_kunai_ammo = 10;
    p1.weight_nothing = 48;

    DifficultyProfile p2;
    p2.min_kills = 10;
    p2.enemy_hp_mult = 3.5f;
    p2.enemy_dmg_mult = 5.0f;
    p2.weight_health_potion = 13;
    p2.weight_speed_potion = 11;
    p2.weight_invincibility_potion = 9;
    p2.weight_kunai_ammo = 10;
    p2.weight_nothing = 50;

    DifficultyProfile p3;
    p3.min_kills = 15;
    p3.enemy_hp_mult = 5.0f;
    p3.enemy_dmg_mult = 10.0f;
    p3.weight_health_potion = 13;
    p3.weight_speed_potion = 11;
    p3.weight_invincibility_potion = 9;
    p3.weight_kunai_ammo = 10;
    p3.weight_nothing = 50;

    DifficultyProfile p4;
    p4.min_kills = 20;
    p4.enemy_hp_mult = 6.5f;
    p4.enemy_dmg_mult = 15.0f;
    p4.weight_health_potion = 11;
    p4.weight_speed_potion = 9;
    p4.weight_invincibility_potion = 7;
    p4.weight_kunai_ammo = 9;
    p4.weight_nothing = 64;

    DifficultyProfile p5;
    p5.min_kills = 25;
    p5.enemy_hp_mult = 8.0f;
    p5.enemy_dmg_mult = 20.0f;
    p5.weight_health_potion = 9;
    p5.weight_speed_potion = 8;
    p5.weight_invincibility_potion = 6;
    p5.weight_kunai_ammo = 7;
    p5.weight_nothing = 70;

    DifficultyProfile p6;
    p6.min_kills = 30;
    p6.enemy_hp_mult = 9.5f;
    p6.enemy_dmg_mult = 25.0f;
    p6.weight_health_potion = 7;
    p6.weight_speed_potion = 6;
    p6.weight_invincibility_potion = 5;
    p6.weight_kunai_ammo = 6;
    p6.weight_nothing = 76;

    DifficultyProfile p7;
    p7.min_kills = 35;
    p7.enemy_hp_mult = 11.0f;
    p7.enemy_dmg_mult = 30.0f;
    p7.weight_health_potion = 5;
    p7.weight_speed_potion = 4;
    p7.weight_invincibility_potion = 4;
    p7.weight_kunai_ammo = 5;
    p7.weight_nothing = 82;

    perfiles_dificultad.insert(p0);
    perfiles_dificultad.insert(p1);
    perfiles_dificultad.insert(p2);
    perfiles_dificultad.insert(p3);
    perfiles_dificultad.insert(p4);
    perfiles_dificultad.insert(p5);
    perfiles_dificultad.insert(p6);
    perfiles_dificultad.insert(p7);
}

GameManager::LootType GameManager::sortear_recompensa_cofre() {
    DifficultyProfile perfil = obtener_perfil_dificultad();

    int w_hp_pot = perfil.weight_health_potion;
    int w_spd_pot = perfil.weight_speed_potion;
    int w_inv_pot = perfil.weight_invincibility_potion;
    int w_kunai_ammo = perfil.weight_kunai_ammo;
    int w_nothing = perfil.weight_nothing;

    int total = w_hp_pot + w_spd_pot + w_inv_pot + w_kunai_ammo + w_nothing;
    if (total <= 0) {
        return LootType::NOTHING;
    }

    if (rng.is_null()) {
        rng.instantiate();
        rng->randomize();
    }

    int roll = rng->randi_range(0, total - 1);

    if (roll < w_hp_pot) return LootType::HEALTH_POTION;
    roll -= w_hp_pot;
    if (roll < w_spd_pot) return LootType::SPEED_POTION;
    roll -= w_spd_pot;
    if (roll < w_inv_pot) return LootType::INVINCIBILITY_POTION;
    roll -= w_inv_pot;
    if (roll < w_kunai_ammo) return LootType::KUNAI_AMMO;

    return LootType::NOTHING;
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