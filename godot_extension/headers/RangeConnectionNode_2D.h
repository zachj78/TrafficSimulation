#pragma once

#include "ConnectionNode.h"

namespace godot {

    class RangeConnectionNode_2D : public ConnectionNode {
        GDCLASS(RangeConnectionNode_2D, ConnectionNode)

    private:
        float source_lane_start = 0.0f;
        float source_lane_end = 1.0f;

        float target_lane_start = 0.0f;
        float target_lane_end = 1.0f;

        bool two_way = false;

    protected:
        static void _bind_methods();

    public:
        float get_source_lane_start() const { return source_lane_start; }
        void set_source_lane_start(float v) { source_lane_start = v; }

        float get_source_lane_end() const { return source_lane_end; }
        void set_source_lane_end(float v) { source_lane_end = v; }

        float get_target_lane_start() const { return target_lane_start; }
        void set_target_lane_start(float v) { target_lane_start = v; }

        float get_target_lane_end() const { return target_lane_end; }
        void set_target_lane_end(float v) { target_lane_end = v; }

        bool is_two_way() const { return two_way; }
        void set_two_way(bool v) { two_way = v; }
    };

}