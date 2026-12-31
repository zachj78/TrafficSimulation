#pragma once

#include <godot_cpp/classes/path2d.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

    class ConnectionNode : public Path2D {
        GDCLASS(ConnectionNode, Path2D)

    private:
        int from_lane_id = -1;
        int to_lane_id = -1;

    protected:
        static void _bind_methods();

    public:
        int get_from_lane_id() const { return from_lane_id; }
        void set_from_lane_id(int v) { from_lane_id = v; }

        int get_to_lane_id() const { return to_lane_id; }
        void set_to_lane_id(int v) { to_lane_id = v; }
    };
}