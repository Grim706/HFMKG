#include "SetDePrueba.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include "Cofre.h"


using namespace godot;
int SetDePrueba::score = 0;

void SetDePrueba::_bind_methods() {
    ClassDB::bind_method(D_METHOD("add_score", "amount"), &SetDePrueba::add_score);
    ClassDB::bind_method(D_METHOD("get_score"), &SetDePrueba::get_score);
    ClassDB::bind_method(D_METHOD("reset_score"), &SetDePrueba::reset_score);
}


void SetDePrueba :: _ready()
{
      if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
     contenedor_mapa = get_node<Node2D>(NodePath("ContenedorMapa"));
    player = get_node<Player>(NodePath("Player"));

    if (player != nullptr) {
        Node2D *spawn = Object::cast_to<Node2D>(contenedor_mapa->find_child("SpawnPoint", true, false));
        if (spawn != nullptr) {
            player->set_global_position(spawn->get_global_position());
            Vector2 escala_mapa = Vector2(1.0f, 1.0f);
             player->set_scale(escala_mapa);
        } else {
        
            player->set_global_position(Vector2(0, 0));
        }
        player->set_velocity(Vector2(0, 0));

        // 4. Recalcular los límites de la cámara para este nuevo mapa
        player->AjustarCamara();
    }

        // Opción A: teniendo el puntero directo a Cofre y un Ref<PackedScene>
    Cofre *cofre = Object::cast_to<Cofre>(find_child("Cofre", true, false));
    Cofre *cofre2 = Object::cast_to<Cofre>(find_child("Cofre2", true, false));
    Cofre *cofre3 = Object::cast_to<Cofre>(find_child("Cofre3", true, false));
    Ref<PackedScene> coin_scene = ResourceLoader::get_singleton()->load("res://Scenes/coin.tscn");
    Ref<PackedScene> Potion_Speed = ResourceLoader::get_singleton()->load("res://Scenes/speed_potion.tscn");
    Ref<PackedScene> Potion_health = ResourceLoader::get_singleton()->load("res://Scenes/HealthPotion.tscn");

    if (cofre != nullptr && coin_scene.is_valid()) {
        cofre->set_item_scene(coin_scene);
        cofre2->set_item_scene(Potion_Speed);
        cofre3->set_item_scene(Potion_health);
    }

}
void SetDePrueba::add_score(int amount) {
    score += amount;
}

int SetDePrueba::get_score() const {
    return score;
}

void SetDePrueba::reset_score() {
    score = 0;
}




