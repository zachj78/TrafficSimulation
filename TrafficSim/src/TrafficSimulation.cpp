// TrafficSim.cpp : Unit tests for TrafficSimulation.h 

#include <iostream>
#include <limits>
#include "TrafficSimulation.h"

    // Getters: 
    data::Vector2 Sim::getLaneEnd(const data::Lane& lane) {

        if (lane.points.empty()) {
            return data::Vector2(0.0f, 0.0f);
        }

        data::Vector2 pos = {
            lane.points.back().x, 
            lane.points.back().y, 
        };

        return pos;
    }

    // Update data on fixed time-step
    void Sim::update() {
    }

    //void updateTrafficLights(double dt);
    //void updatePerception(); -> for later, using IDM model
    void Sim::calculateCarAcceleration(double dt) {
        // Resize each step, cars will enter/leave simulation at boundary eventually
        accelerationBuffer.reserve(cars.size());
        
        for (size_t i = 0; i < cars.size(); i++) {
            const auto& car = cars[i]; 

            double accel = car.maxAccel;

            // Check for car up ahead
            // find closest car ahead from current lane of cars (calculate distance between, keeping minDistance:carID)
            const auto& lane = lanes[car.laneId];
            const auto& carsInLane = lane.cars;
            
            data::CarID closestCarAhead = UINT32_MAX;
            double minDistance = std::numeric_limits<double>::max();

            for (size_t j = 0; j < carsInLane.size(); j++) {
                const auto& currCar = cars[carsInLane[j]];
                if (currCar.id != car.id) {
                    // Check position against this cars position, then 
                    double positionDiff = currCar.position - car.position;
                    if (positionDiff > 0) {
                        // Car is ahead
                        if (positionDiff < minDistance) {
                            // Update min distance and closestCar
                            minDistance = positionDiff; 
                            closestCarAhead = currCar.id;
                        }
                    }
                }
            }

            // [LEAVE OFF] 
            // Now min distance and closest car ahead can be used to drive acceleration based on distance
            // Should maintain gap of car.safeDistance, position is at end of car, so following cars do not need to take into account a length offset from position
        }
    };

    // Called after calculating acceleration, uses acceleration buffer to drive movement
    void Sim::updateCarMovement(double dt) {
        
    };
    
    //void Sim::processLaneTransitions();