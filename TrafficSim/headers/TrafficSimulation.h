#pragma once

#include <iostream>
#include <cstdint>
#include "simulation_data.h"

// Actual traffic sim, this will be linked to GODOT via cpp implementation unit 

// Simulator class
class Sim {
public:

    Sim() = default;

    data::Vector2 getLaneEnd(const data::Lane& lane);

    // Update data on fixed time-step
    void update();


    // Getters
    // Allows game engine to see internal sim library
    const data::Lane* getLane(uint32_t laneID) const {
        for (const auto& lane : lanes) {
            if (lane.id == laneID) {
                return &lane;
            }
        }

        return nullptr;
    }
    data::Lane* getLane(uint32_t laneID) {
        for (auto& lane : lanes) {
            if (lane.id == laneID) {
                return &lane;
            }
        }

        return nullptr;
    }

    const std::vector<data::Car>& getCars() {
        return cars;
    }
    const data::Car* getCar(uint32_t carID) const {
        for (const auto& car : cars) {
            if (car.id == carID) {
                return &car;
            }
        }

        return nullptr;
    };
    data::Car* getCar(uint32_t carID) {
        for (auto& car : cars) {
            if (car.id == carID) {
                return &car;
            }
        }

        return nullptr;
    };
    data::Vector2 get_position_on_lane_2d(
        uint32_t laneID,
        double distance
    ) {
        auto* lane = getLane(laneID);

        if (lane == nullptr) {
            return data::Vector2(0.0, 0.0);
        }

        const auto& points = lane->points;

        if (points.empty()) {
            return data::Vector2(0.0, 0.0);
        }

        if (points.size() == 1) {
            return data::Vector2(points[0].x, points[0].y);
        }

        if (points.size() < 2) {
            return data::Vector2{
                points[0].x, points[0].y
            };
        }

        double travelled = 0.0;

        for (size_t i = 1; i < points.size(); i++) {

            data::Vector2 a = data::Vector2{ points[i - 1].x, points[i - 1].y };
            data::Vector2 b = data::Vector2{ points[i].x, points[i].y };

            double segmentLength = a.distanceTo(b);

            if (travelled + segmentLength >= distance) {

                double t = segmentLength > 0.0
                    ? (distance - travelled) / segmentLength
                    : 0.0;

                return data::Vector2::lerp(a, b, t);
            }

            travelled += segmentLength;
        }

        return data::Vector2{ points.back().x, points.back().y };
    }

    // Setters 
    // Allows game engine to modify internal sim library state
    void addLane(uint32_t laneID, std::vector<data::Vector2> points) {

        if (points.empty()) {
            return;
        }

        // First point in the spline
        data::Vector2 start = points.front();

        // Create your lane
        data::Lane lane(
            laneID,
            data::Vector2::vec2arr_toVector3(points), 
            data::Vector3(start.x, start.y, 0.0f),
            0.0f  // Angle
        );

        lanes.push_back(lane);
    }

    void addLaneConnection(
        data::LaneID from_lane_id, 
        data::LaneID to_lane_id,
        data::LaneConnectionType connectionType, 
        float angle, 
        bool isEndToStart = true, 
        float srcRangeStart = 0.0f, 
        float srcRangeEnd = 0.0f,
        float targetRangeStart = 0.0f,
        float targetRangeEnd = 0.0f
    ) { 
        data::LaneConnection laneConnection = data::LaneConnection(
            from_lane_id, 
            to_lane_id,
            isEndToStart, 
            angle, 
            connectionType, 
            srcRangeStart, srcRangeEnd, 
            targetRangeStart, targetRangeEnd
        );

        laneConnections.connections.push_back(laneConnection);
        // Point incoming/outgoing lane ids at connection to maintain bi-map 
        laneConnections.incoming[to_lane_id].push_back(laneConnections.connections.size() - 1);
        laneConnections.outgoing[from_lane_id].push_back(laneConnections.connections.size() - 1);
    }

    void addCar(data::Car car) {
        cars.push_back(std::move(car));
    }

private:

    // MAIN SIMULATION FUNCTIONS =========================================
    //void updateTrafficLights(double dt);
    //void updatePerception(); -> for later, using IDM model
    void calculateCarAcceleration(double dt);

    // Called after calculating acceleration, uses acceleration buffer to drive movement
    void updateCarMovement(double dt);
    
    //void processLaneTransitions();

    // MEMBERS ===========================================================
    std::vector<data::Car> cars = {};
    std::vector<data::Lane> lanes = {};
    data::LaneGraph laneConnections = {};
    std::vector<data::TrafficLight> trafficLights = {};

    // Holds each car's acceleration BEFORE moving car positions
    // Indexed carID::i
    // size == cars.size();
    std::vector<double> accelerationBuffer = {};
};