#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {
    class CarNode_2D : public godot::Node2D {
        GDCLASS(CarNode_2D, godot::Node2D)

    private:
        int car_id = -1;

        double length = 4.5;
        double initial_speed = 0.0;

        double max_speed = 15.0;
        double max_accel = 2.5;
        double safe_distance = 3.0;

    protected:
        static void _bind_methods();

    public:
        int get_car_id() const { return car_id; }
        void set_car_id(int v) { car_id = v; }

        double get_length() const { return length; }
        void set_length(double v) { length = v; }

        double get_initial_speed() const { return initial_speed; }
        void set_initial_speed(double v) { initial_speed = v; }

        double get_max_speed() const { return max_speed; }
        void set_max_speed(double v) { max_speed = v; }

        double get_max_accel() const { return max_accel; }
        void set_max_accel(double v) { max_accel = v; }

        double get_safe_distance() const { return safe_distance; }
        void set_safe_distance(double v) { safe_distance = v; }
    };
};