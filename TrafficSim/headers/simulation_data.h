#pragma once

#include <vector>
#include <cstdint>
#include <cmath>
#include <unordered_map>

// POD structs for simulating traffic rules and vehicle behavior
// Aims to use POD structs and AOS layout for simplicity, can be optimized later
namespace data {
    struct Vector3;

    struct Vector2 {
        double x;
        double y;

        // Addition, subtraction, multiplication and division operators
        Vector2 operator-(const Vector2& v2) {
            return Vector2{
                x - v2.x,
                y - v2.y
            };
        }

        Vector2 operator+(const Vector2& v2) {
            return Vector2{
                x + v2.x,
                y + v2.y
            };
        }

        Vector2 operator+=(const Vector2& v2) {
            x += v2.x;
            y += v2.y;
            return *this;
        }

        Vector2 operator-=(const Vector2& v2) {
            x -= v2.x;
            y -= v2.y;
            return *this;
        }

        Vector2 operator*(const Vector2& v2) {
            return Vector2{
                x * v2.x,
                y * v2.y
            };
        }

        Vector2 operator/(const Vector2& v2) {
            return Vector2{
                x / v2.x,
                y / v2.y
            };
        }

        Vector2 operator*=(const Vector2& v2) {
            x *= v2.x;
            y *= v2.y;
            return *this;
        }

        Vector2 operator/=(const Vector2& v2) {
            x /= v2.x;
            y /= v2.y;
            return *this;
        }

        // dot product
        double dot(const Vector2& v2) {
            return x * v2.x + y * v2.y; 
        }

        // Length
        double length() {
            return std::sqrt(
                std::pow(x, 2) +
                std::pow(y, 2)
            );
        }

        static std::vector<Vector3> vec2arr_toVector3(
            const std::vector<Vector2>& in,
            double z_fillValue = 0.0
        );

        double distanceTo(Vector2 b) {
            return std::hypot(b.x - x, b.y - y);
        };

        static constexpr Vector2 lerp(const Vector2& a, const Vector2& b, float t) noexcept {
            return {
                std::lerp(a.x, b.x, t),
                std::lerp(a.y, b.y, t)
            };
        }
    };

    struct Vector3 {
        double x;
        double y;
        double z;

        static std::vector<Vector2> vec3arr_toVector2(
            const std::vector<Vector3>& in
        );

        // Addition, subtraction, multiplication and division operators
        Vector3 operator-(const Vector3& v2) {
            return Vector3{
                x - v2.x,
                y - v2.y,
                z - v2.z
            };
        }

        Vector3 operator+(const Vector3& v2) {
            return Vector3{
                x + v2.x,
                y + v2.y,
                z + v2.z
            };
        }

        Vector3 operator+=(const Vector3& v2) {
            x += v2.x;
            y += v2.y;
            z += v2.z;
            return *this;
        }

        Vector3 operator-=(const Vector3& v2) {
            x -= v2.x;
            y -= v2.y;
            z -= v2.z;
            return *this;
        }

        Vector3 operator*(const Vector3& v2) {
            return Vector3{
                x * v2.x,
                y * v2.y,
                z * v2.z
            };
        }

        Vector3 operator/(const Vector3& v2) {
            return Vector3{
                x / v2.x,
                y / v2.y,
                z / v2.z
            };
        }

        Vector3 operator*=(const Vector3& v2) {
            x *= v2.x;
            y *= v2.y;
            z *= v2.z;
            return *this;
        }

        Vector3 operator/=(const Vector3& v2) {
            x /= v2.x;
            y /= v2.y;
            z /= v2.z;
            return *this;
        }

        // Cross/dot product
        Vector3 cross(const Vector3& v2) {
            return Vector3{
                y * v2.z - v2.y * z,
                z * v2.x - v2.z * x,
                x * v2.y - v2.x * y
            };
        }

        double dot(const Vector3& v2) {
            return x * v2.x + y * v2.y + z * v2.z;
        }

        // Length
        double length() {
            return std::sqrt(
                std::pow(x, 2) + 
                std::pow(y, 2) +
                std::pow(z, 2)
            );
        }
    };

    // Implementations

    inline std::vector<Vector3> Vector2::vec2arr_toVector3(
        const std::vector<Vector2>& in,
        double z_fillValue
    ) {
        std::vector<Vector3> tmp;
        tmp.reserve(in.size());

        for (const auto& val : in) {
            tmp.push_back(Vector3{ val.x, val.y, z_fillValue });
        }

        return tmp;
    }

    inline std::vector<Vector2> Vector3::vec3arr_toVector2(
        const std::vector<Vector3>& in
    ) {
        std::vector<Vector2> tmp;
        tmp.reserve(in.size());

        for (const auto& val : in) {
            tmp.push_back(Vector2{ val.x, val.y });
        }

        return tmp;
    }

    using LaneID = uint32_t;
    using CarID = uint32_t;

    enum class TrafficLightState : uint8_t {
        RED, GREEN
    };

    enum class LaneConnectionType : uint8_t {
        CONTINUE,
        MERGE_LEFT,
        MERGE_RIGHT,
        SPLIT_LEFT,
        SPLIT_RIGHT
    };

    struct Lane {
        LaneID id;

        // Points along lane 
        std::vector<Vector3> points; 

        // Relative starting position
        Vector3 startPos; 

        // Relative direction (radians)
        float angle = 0.0f;

        std::vector<CarID> cars; 

        Lane(LaneID id, 
            std::vector<Vector3> points,
            Vector3 startPos, 
            float angle
        )
            : id(id),
            points(std::move(points)),
            startPos(startPos),
            angle(angle),
            cars()
        {
        }

        void attachCars(std::vector<CarID> carIDs) {
            cars.reserve(cars.size() + carIDs.size());
            cars.insert(cars.end(), carIDs.begin(), carIDs.end());
        };

        double length() {
            return (points[points.size() - 1] - startPos).length();
        }

        // returns 1D distance along lane from vector3 point
        // handles points off lane
        double distanceAlongLane(const Vector3& position) const {
            double totalDistance = 0.0;
            double bestDistance = std::numeric_limits<double>::max();
            double bestAlongLane = 0.0;

            for (size_t i = 0; i < points.size(); ++i) {
                Vector3 a = (i == 0) ? startPos : points[i - 1];
                Vector3 b = points[i];

                Vector3 ab = b - a;
                Vector3 ap = position - a;

                double segmentLength = ab.length();

                if (segmentLength == 0.0)
                    continue;

                double t = ap.dot(ab) / (segmentLength * segmentLength);
                t = std::clamp(t, 0.0, 1.0);

                Vector3 closestPoint = a + ab * t;
                double dist = (position - closestPoint).length();

                if (dist < bestDistance) {
                    bestDistance = dist;
                    bestAlongLane = totalDistance + t * segmentLength;
                }

                totalDistance += segmentLength;
            }

            return bestAlongLane;
        }

        // return vector3 point from 1D distance along lane
        // handles points off of lane
        Vector3 positionAtDistance(double distance) const {
            for (size_t i = 0; i < points.size(); ++i) {
                Vector3 a = (i == 0) ? startPos : points[i - 1];
                Vector3 b = points[i];

                Vector3 ab = b - a;
                double segmentLength = ab.length();

                if (segmentLength == 0.0)
                    continue;

                if (distance <= segmentLength) {
                    double t = distance / segmentLength;
                    return a + ab * t;
                }

                distance -= segmentLength;
            }

            // Distance exceeds lane length: return lane endpoint
            return points.empty() ? startPos : points.back();
        }
    };

    struct LaneConnection {
        LaneID from;
        LaneID to;

        // 1D ranges defining connection length
        // 1D range along 'from' lane
        float srcRangeStart = 0.0f; 
        float srcRangeEnd = 0.0f;
        // 1D range along 'to' lane 
        float targetRangeStart = 0.0f; 
        float targetRangeEnd = 0.0f;
        bool isEndToStart = false; // override for endpoint->startpoint connections(point to point connections, rather than line to line)

        float angle; // signed angle in radians
        LaneConnectionType type; // classified by angle, used for car agent decision making

        LaneConnection(
            LaneID to,
            LaneID from,
            bool isEndToStart,
            float angle,
            LaneConnectionType type,
            float srcRangeStart = 0.0f, float srcRangeEnd = 0.0f,
            float targetRangeStart = 0.0f, float targetRangeEnd = 0.0f
        ): to(to), from(from), isEndToStart(isEndToStart), type(type), 
            srcRangeStart(srcRangeStart), srcRangeEnd(srcRangeEnd), 
            targetRangeStart(targetRangeStart), targetRangeEnd(targetRangeEnd)
        {
        
        }
    };

    struct LaneGraph {
        std::vector<LaneConnection> connections;

        // Lane : outgoing connections index
        std::unordered_map<LaneID, std::vector<size_t>> outgoing;
        // Lane : incoming connections index
        std::unordered_map<LaneID, std::vector<size_t>> incoming;
    };

    struct TrafficLight {
        double position;
        LaneID laneID;
        TrafficLightState state;
        double timer;
        double cycleDuration;

        TrafficLight(
            double position,
            LaneID laneID,
            TrafficLightState state,
            double timer = 0.0,
            double cycleDuration = 5.0
        )
            : position(position),
            laneID(laneID),
            state(state),
            timer(timer),
            cycleDuration(cycleDuration)
        {
        }

        void update(double dt) {
            timer += dt;

            if (timer >= cycleDuration) {
                timer = 0.0;
                state = (state == TrafficLightState::RED)
                    ? TrafficLightState::GREEN
                    : TrafficLightState::RED;
            }
        }
    };

    struct Car {
        CarID id;
        LaneID laneId;

        double length; // in meters
        double position; // at end of car
        double speed; // 1D 

        double maxSpeed;
        double maxAccel;
        double safeDistance;

        Car(
            CarID id,
            LaneID laneId,
            double position,
            double speed,
            double length = 1.5,
            double maxSpeed = 15.0,
            double maxAccel = 2.5,
            double safeDistance = 3.0
        )
            : id(id),
            laneId(laneId),
            position(position),
            speed(speed),
            length(length),
            maxSpeed(maxSpeed),
            maxAccel(maxAccel),
            safeDistance(safeDistance)
        {
        }
    };
}