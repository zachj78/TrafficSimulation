#include "RangeConnectionNode_2D.h"

using namespace godot;

void RangeConnectionNode_2D::_bind_methods() {

    // Source lane range
    ClassDB::bind_method(D_METHOD("get_source_lane_start"), &RangeConnectionNode_2D::get_source_lane_start);
    ClassDB::bind_method(D_METHOD("set_source_lane_start", "value"), &RangeConnectionNode_2D::set_source_lane_start);

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "source_lane_start"),
        "set_source_lane_start",
        "get_source_lane_start"
    );

    ClassDB::bind_method(D_METHOD("get_source_lane_end"), &RangeConnectionNode_2D::get_source_lane_end);
    ClassDB::bind_method(D_METHOD("set_source_lane_end", "value"), &RangeConnectionNode_2D::set_source_lane_end);

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "source_lane_end"),
        "set_source_lane_end",
        "get_source_lane_end"
    );

    // Target lane range
    ClassDB::bind_method(D_METHOD("get_target_lane_start"), &RangeConnectionNode_2D::get_target_lane_start);
    ClassDB::bind_method(D_METHOD("set_target_lane_start", "value"), &RangeConnectionNode_2D::set_target_lane_start);

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "target_lane_start"),
        "set_target_lane_start",
        "get_target_lane_start"
    );

    ClassDB::bind_method(D_METHOD("get_target_lane_end"), &RangeConnectionNode_2D::get_target_lane_end);
    ClassDB::bind_method(D_METHOD("set_target_lane_end", "value"), &RangeConnectionNode_2D::set_target_lane_end);

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "target_lane_end"),
        "set_target_lane_end",
        "get_target_lane_end"
    );

    // is_two_way flag check
    ClassDB::bind_method(D_METHOD("is_two_way"), &RangeConnectionNode_2D::is_two_way);
    ClassDB::bind_method(D_METHOD("set_two_way"), &RangeConnectionNode_2D::set_two_way);

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "two_way"),
        "is_two_way",
        "set_two_way"
    );
}