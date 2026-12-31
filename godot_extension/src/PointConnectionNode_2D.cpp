#include "PointConnectionNode_2D.h"

using namespace godot;

void PointConnectionNode_2D::_bind_methods() {

    // Source lane position
    ClassDB::bind_method(D_METHOD("get_source_lane_position"), &PointConnectionNode_2D::get_source_lane_position);

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "source_lane_position"),
        "set_source_lane_position",
        "get_source_lane_position"
    );

    // Target lane position
    ClassDB::bind_method(D_METHOD("get_target_lane_position"), &PointConnectionNode_2D::get_target_lane_position);
    ClassDB::bind_method(D_METHOD("set_target_lane_position", "value"), &PointConnectionNode_2D::set_target_lane_position);

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "target_lane_start"),
        "set_target_lane_start",
        "get_target_lane_start"
    );

    // Connection flags
    // Point to point flag
    ClassDB::bind_method(D_METHOD("is_end_to_start"), &PointConnectionNode_2D::is_end_to_start);

    ClassDB::bind_method(D_METHOD("is_point_merge"), &PointConnectionNode_2D::is_point_merge);

    ClassDB::bind_method(D_METHOD("is_point_diverge"), &PointConnectionNode_2D::is_point_diverge);

    // Angle
    ClassDB::bind_method(D_METHOD("get_angle"), &PointConnectionNode_2D::get_angle);
    ClassDB::bind_method(D_METHOD("set_angle", "value"), &PointConnectionNode_2D::set_angle);

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "angle"),
        "set_angle",
        "get_angle"
    );
}