#pragma once

#include "ConnectionNode.h"

namespace godot {

    class PointConnectionNode_2D : public ConnectionNode {
        GDCLASS(PointConnectionNode_2D, ConnectionNode)

    private:
        float source_lane_position = 1.0f;
        float target_lane_position = 0.0f;

        float angle = 0.0f;

    protected:
        static void _bind_methods();

    public:
        float get_source_lane_position() const {
            return source_lane_position;
        }

        void set_source_lane_position(float v) {
            source_lane_position = v;
        }

        float get_target_lane_position() const {
            return target_lane_position;
        }

        void set_target_lane_position(float v) {
            target_lane_position = v;
        }

        float get_angle() const { return angle; }
        void set_angle(float v) { angle = v; }

        bool is_end_to_start() const {
            return source_lane_position == 1.0f &&
                target_lane_position == 0.0f;
        }

        bool is_point_merge() const {
            return source_lane_position == 1.0f &&
                target_lane_position > 0.0f;
        }

        bool is_point_diverge() const {
            return source_lane_position < 1.0f &&
                target_lane_position == 0.0f;
        }
    };

}