#include "ConnectionNode.h"

using namespace godot;

void ConnectionNode::_bind_methods() {

    // From lane ID
    ClassDB::bind_method(
        D_METHOD("get_from_lane_id"),
        &ConnectionNode::get_from_lane_id
    );

    ClassDB::bind_method(
        D_METHOD("set_from_lane_id", "value"),
        &ConnectionNode::set_from_lane_id
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "from_lane_id"),
        "set_from_lane_id",
        "get_from_lane_id"
    );

    // To lane ID
    ClassDB::bind_method(
        D_METHOD("get_to_lane_id"),
        &ConnectionNode::get_to_lane_id
    );

    ClassDB::bind_method(
        D_METHOD("set_to_lane_id", "value"),
        &ConnectionNode::set_to_lane_id
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "to_lane_id"),
        "set_to_lane_id",
        "get_to_lane_id"
    );
}