#include "register_types.h"
#include "traffic_simulation_godot.h"
#include "CarNode.h"
#include "LaneNode.h"
#include "ConnectionNode.h"

#include <godot_cpp/core/class_db.hpp>

namespace godot {

    void initialize_gdextension_types(
        ModuleInitializationLevel p_level
    ) {
        if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
            return;
        }

        ClassDB::register_class<TrafficSim_GD>();
        ClassDB::register_class<CarNode_2D>();
        ClassDB::register_class<LaneNode_2D>();
        ClassDB::register_class<ConnectionNode>();
    }

    void uninitialize_gdextension_types(
        ModuleInitializationLevel p_level
    ) {
        if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
            return;
        }
    }

}