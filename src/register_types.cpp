#include "register_types.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

#include "Player.h"
#include "Menu.h"
#include "BossBase.h"
#include "item_data.h"
#include "inventory.h"
#include "inventory_list_ui.h"
#include "map_controller.h"
#include "kunai.hpp"
#include "ninja.hpp"

using namespace godot;

void initialize_gdextension_types(ModuleInitializationLevel p_level)
{
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	GDREGISTER_CLASS(Player);
	GDREGISTER_CLASS(Menu);
	GDREGISTER_CLASS(BossBase);
	GDREGISTER_CLASS(ItemData);
	GDREGISTER_CLASS(Inventory);
	GDREGISTER_CLASS(InventoryListUI);
	GDREGISTER_CLASS(MapController);
	GDREGISTER_CLASS(Kunai);
	GDREGISTER_CLASS(Ninja);
}

void uninitialize_gdextension_types(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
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