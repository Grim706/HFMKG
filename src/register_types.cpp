#include "register_types.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

#include "Player.h"
#include "Menu.h"
#include "Pig.h"
#include "Proyectil.h"
#include "Bandido.h"
#include "BombEnemy.h"
#include "GameOverScreen.h"
#include "GameState.h"
#include "register_types.h"
#include "TopScores.h"
#include "scoreboard_screen.h"
#include "GameManager.h"
#include "Puerta.h"
#include "PuertaAutomatica.h"
#include "Lava.h"
#include "SetDePrueba.h"
#include "BossBase.h"
#include "Portal.h"
#include "Undead.h"
#include "SceneTransition.h"
#include "MenuPausa.h"
#include "Cofre.h"
#include "ItemPickup.h"
#include "item_data.h"
#include "inventory.h"
#include "inventory_list_ui.h"
#include "Player/ninja.h"
#include "Player/Kunai.h"


using namespace godot;
static GameState *game_state_instance = nullptr;

void initialize_gdextension_types(ModuleInitializationLevel p_level)
{
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	GDREGISTER_CLASS(Player);
	GDREGISTER_CLASS(Menu);
	GDREGISTER_CLASS(Pig);
	GDREGISTER_CLASS(Proyectil);
	GDREGISTER_CLASS(Bandido);
	GDREGISTER_CLASS(BombEnemy);
	GDREGISTER_CLASS(GameOverScreen);
	GDREGISTER_CLASS(GameState);
	GDREGISTER_CLASS(ScoreboardScreen);
	GDREGISTER_CLASS(TopScores);
	GDREGISTER_CLASS(GameManager);
	GDREGISTER_CLASS(Puerta);
	GDREGISTER_CLASS(PuertaAutomatica);
	GDREGISTER_CLASS(Lava);
	GDREGISTER_CLASS(SetDePrueba);
	GDREGISTER_CLASS(BossBase);
	GDREGISTER_CLASS(Portal);
	GDREGISTER_CLASS(Undead);
	GDREGISTER_CLASS(SceneTransition);
	GDREGISTER_CLASS(MenuPausa);
	GDREGISTER_CLASS(Cofre);
	GDREGISTER_CLASS(ItemPickup);
	GDREGISTER_CLASS(ItemData);
	GDREGISTER_CLASS(Inventory);
	GDREGISTER_CLASS(InventoryListUI);
	GDREGISTER_CLASS(Ninja);
	GDREGISTER_CLASS(Kunai);
	if (game_state_instance == nullptr) {
		game_state_instance = memnew(GameState);
	}
}

void uninitialize_gdextension_types(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	if (game_state_instance != nullptr) {
		memdelete(game_state_instance);
		game_state_instance = nullptr;
	}
}

extern "C"
{
	// Initialization
	GDExtensionBool GDE_EXPORT hfmkg_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
	{
		GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
		init_obj.register_initializer(initialize_gdextension_types);
		init_obj.register_terminator(uninitialize_gdextension_types);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
}