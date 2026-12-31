#include "LaneNode_2D.h"

using namespace godot;

void LaneNode_2D::_bind_methods() {

    ClassDB::bind_method(D_METHOD("set_lane_id", "value"), &LaneNode_2D::set_lane_id);
    ClassDB::bind_method(D_METHOD("get_lane_id"), &LaneNode_2D::get_lane_id);

    ADD_PROPERTY(PropertyInfo(Variant::INT, "lane_id"), "set_lane_id", "get_lane_id");
}