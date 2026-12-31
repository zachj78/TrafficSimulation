#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/variant/packed_vector2_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/path2d.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/curve2d.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/editor_interface.hpp>


#include "TrafficSimulation.h"
#include "CarNode_2D.h"
#include "LaneNode_2D.h"
#include "ConnectionNode.h"
#include "RangeConnectionNode_2D.h"
#include "PointConnectionNode_2D.h"

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace godot;
constexpr float MATH_PI = 3.14159; 

// Contains all struct/class definitons needed for 2D spatial partition building of 'TrafficSim_GD::laneEndPoints
namespace Partition_2D {
    // Point -> Lane projection implementation ==================
    struct ProjectionResult {
        godot::Vector2 point;
        float t;
        float distance_squared;
    
        static ProjectionResult project_point_onto_segment(
            const godot::Vector2& P,
            const godot::Vector2& A,
            const godot::Vector2& B
        ) {
            godot::Vector2 AB = B - A;

            float length_squared = AB.length_squared();

            if (length_squared < 0.000001f) {
                return {
                    A,
                    0.0f,
                    P.distance_squared_to(A)
                };
            }

            float t = (P - A).dot(AB) / length_squared;

            t = godot::Math::clamp(t, 0.0f, 1.0f);

            godot::Vector2 projected = A + AB * t;

            return {
                projected,
                t,
                P.distance_squared_to(projected)
            };
        }
    };

    struct LaneProjection {
        godot::Vector2 point;
        float distance_squared;
        float lane_position;
        int segment_index;

        static LaneProjection find_closest_lane_point(
            const godot::Vector2& car_pos,
            const godot::PackedVector2Array& lane_points
        ) {
            LaneProjection best = {
                {},
                std::numeric_limits<float>::max(),
                0.0f,
                -1
            };

            float accumulated_distance = 0.0f;

            for (int i = 0; i < lane_points.size() - 1; i++) {

                const godot::Vector2& A = lane_points[i];
                const godot::Vector2& B = lane_points[i + 1];

                float segment_length = A.distance_to(B);

                ProjectionResult projection =
                    ProjectionResult::project_point_onto_segment(car_pos, A, B);

                if (projection.distance_squared < best.distance_squared) {

                    best.point = projection.point;
                    best.distance_squared = projection.distance_squared;

                    // Distance from lane beginning to projected point.
                    best.lane_position =
                        accumulated_distance +
                        projection.t * segment_length;

                    best.segment_index = i;
                }

                accumulated_distance += segment_length;
            }

            return best;
        }
    };

    // 2D cell partitioning ======================================
    constexpr float CELL_SIZE = 128.0f; // smaller/larger based on network density

    struct CellCoord {
        int x;
        int y;

        bool operator==(const CellCoord& b) const {
            return x == b.x && y == b.y;
        }
    };

    struct CellCoordHash {
        size_t operator()(const CellCoord& b) const {
            size_t h1 = std::hash<int>{}(b.x);
            size_t h2 = std::hash<int>{}(b.y);

            return h1 ^ (h2 << 1);
        }
    };


    static CellCoord get_cell(godot::Vector2 pos) {
        return {
            (int)std::floor(pos.x / CELL_SIZE),
            (int)std::floor(pos.y / CELL_SIZE)
        };
    };

    struct LaneEndPoint_2D {
        bool isStart; // lanes are directional, flags start/end point 
        data::LaneID laneID;
        Vector2 pos; // position of end point
    };

    struct LaneSegment_2D {
        data::LaneID laneID; 
        Vector2 startPos; 
        Vector2 endPos;
    };

    // Lane data cached by cell
    // Can seperate this data later if update frequencies are way different or data endpoint cell occupancy drastically varies from segment cell occupancy
    struct CachedLaneData_2D {
        std::vector<LaneEndPoint_2D> endpoints;
        std::vector<LaneSegment_2D> segments;
    };
};

class TrafficSim_GD : public Node2D {
    GDCLASS(TrafficSim_GD, Node2D);

private:

    // Toggles/User setting variables(figure out how to expose through Godot)
    bool inDebug = true;

    // Actual simulation engine
    Sim simulation;

    // FOR 2D : 
    // 
    // Cached spatial query of endpoints and segments over lane network coordinate system, partitioned into cells
    std::unordered_map<
        Partition_2D::CellCoord,
        Partition_2D::CachedLaneData_2D,
        Partition_2D::CellCoordHash
    > cellCachedLaneData_2D;

    // [TODO] : Figure out better way to store this shit other than raw pointers, maybe just use car_id and lane_id, if streaming roads and cars this might be an issue later
    std::unordered_map <
        Partition_2D::CellCoord,
        std::vector<godot::CarNode*>,
        Partition_2D::CellCoordHash
    > cachedCarNodes_2D;

    // Rendering geometry - 2D
    std::unordered_map<uint32_t, godot::LaneNode*> laneNodes;
    std::unordered_map<uint32_t, Vector2> carGeometry;

protected:
    static void _bind_methods();

public:

    TrafficSim_GD();

    // adds car to simulation
    void add_car(
        uint32_t carID,
        uint32_t laneID,
        double position,
        double velocity
    );

    PackedVector2Array get_car_positions();

    // Loads Path2D nodes as lanes into simulation
    void registerSceneToSimulation_2D();

    // helper functions 
    // lane segment cell caching 
    void cache_lane_segments(
        uint32_t laneID, 
        const Vector2& start, 
        const Vector2& end
    );

    void _physics_process(double delta) override;

    void _draw() override;
};