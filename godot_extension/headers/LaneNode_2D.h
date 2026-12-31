#pragma once

#include <godot_cpp/classes/path2d.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {
    class LaneNode_2D : public godot::Path2D {
        GDCLASS(LaneNode_2D, godot::Path2D)

    private:
        int lane_id;

    protected:
        static void _bind_methods();

    public:
        int get_lane_id() const { return lane_id; }
        void set_lane_id(int v) { lane_id = v; }
    };
};