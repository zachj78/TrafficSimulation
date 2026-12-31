#pragma once

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>

namespace godot
{
    void initialize_gdextension_types(
        ModuleInitializationLevel p_level
    );

    void uninitialize_gdextension_types(
        ModuleInitializationLevel p_level
    );
}