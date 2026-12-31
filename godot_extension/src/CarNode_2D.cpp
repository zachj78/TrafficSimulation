#include "CarNode_2D.h"

using namespace godot;

void CarNode_2D::_bind_methods() {

    ClassDB::bind_method(D_METHOD("set_car_id", "value"), &CarNode_2D::set_car_id);
    ClassDB::bind_method(D_METHOD("get_car_id"), &CarNode_2D::get_car_id);

    ClassDB::bind_method(D_METHOD("set_length", "value"), &CarNode_2D::set_length);
    ClassDB::bind_method(D_METHOD("get_length"), &CarNode_2D::get_length);

    ClassDB::bind_method(D_METHOD("set_initial_speed", "value"), &CarNode_2D::set_initial_speed);
    ClassDB::bind_method(D_METHOD("get_initial_speed"), &CarNode_2D::get_initial_speed);

    ClassDB::bind_method(D_METHOD("set_max_speed", "value"), &CarNode_2D::set_max_speed);
    ClassDB::bind_method(D_METHOD("get_max_speed"), &CarNode_2D::get_max_speed);

    ClassDB::bind_method(D_METHOD("set_max_accel", "value"), &CarNode_2D::set_max_accel);
    ClassDB::bind_method(D_METHOD("get_max_accel"), &CarNode_2D::get_max_accel);

    ClassDB::bind_method(D_METHOD("set_safe_distance", "value"), &CarNode_2D::set_safe_distance);
    ClassDB::bind_method(D_METHOD("get_safe_distance"), &CarNode_2D::get_safe_distance);

    ADD_PROPERTY(PropertyInfo(Variant::INT, "car_id"), "set_car_id", "get_car_id");

    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "length"), "set_length", "get_length");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "initial_speed"), "set_initial_speed", "get_initial_speed");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_speed"), "set_max_speed", "get_max_speed");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_accel"), "set_max_accel", "get_max_accel");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "safe_distance"), "set_safe_distance", "get_safe_distance");
}