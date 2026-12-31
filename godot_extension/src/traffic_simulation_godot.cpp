#include "traffic_simulation_godot.h"

using namespace godot;

// Bind methods to gdscript
void TrafficSim_GD::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("add_car", "car_id", "lane_id", "position", "velocity"),
        &TrafficSim_GD::add_car
    );

    ClassDB::bind_method(
        D_METHOD("get_car_positions"),
        &TrafficSim_GD::get_car_positions
    );

    ClassDB::bind_method(
        D_METHOD("registerSceneToSimulation_2D"),
        &TrafficSim_GD::registerSceneToSimulation_2D
    );
}

// TrafficSim_GD methods
TrafficSim_GD::TrafficSim_GD()
    : simulation()
{
}

// Add cars programatically, keep this function but add more metadata to godot car node(pos, velocity, max speed and accel, safe distance) -> further parametize
// Adding lanes programatically kinda sucks, this isnt as bad and can be used to test agent behavior at scale later
void TrafficSim_GD::add_car(
    uint32_t carID,
    uint32_t laneID,
    double position,
    double velocity
) {
    UtilityFunctions::print("LANE ID: ", laneID);

    double totalLength = 0.0;
    data::Lane* lane = simulation.getLane(laneID);

    for (size_t i = 1; i < lane->points.size(); i++) {
        data::Vector2 a = data::Vector2{ lane->points[i - 1].x, lane->points[i - 1].y };
        data::Vector2 b = data::Vector2{ lane->points[i].x, lane->points[i].y };

        double segment = a.distanceTo(b);
        totalLength += segment;

        if (totalLength >= position) {
            UtilityFunctions::print(
                "Segment: ", i,
                " Start: ", a.x, ", ", a.y,
                " End: ", b.x, ", ", b.y,
                " Accumulated: ", totalLength
            );
            break;
        }
    }


    if (lane == nullptr) {
        std::cerr << "ERROR: Lane " << laneID << " does not exist!\n";
        return;
    }

    // Find corresponding lane node
    godot::Node* root = get_tree()->get_current_scene();

    godot::LaneNode_2D* laneNode = nullptr;

    for (int i = 0; i < root->get_child_count(); i++) {
        godot::Node* child = root->get_child(i);
        
        godot::Variant laneID_variant = child->get("lane_id");
        if (laneID_variant.get_type() != Variant::NIL) {
            if ((uint32_t)laneID_variant == laneID) {
                laneNode = godot::Object::cast_to<godot::LaneNode_2D>(child);
                break;
            }
        }
    }

    if (!laneNode) {
        UtilityFunctions::printerr("Lane node not found: ", laneID);
        return;
    }

    // Calculate car position
    data::Vector2 car2dPos = simulation.get_position_on_lane_2d(laneID, position);

    // Create car node
    godot::Node2D* carNode = memnew(godot::Node2D);
    carNode->set_name("Car_" + godot::String::num_uint64(carID));

    // Position relative to lane
    carNode->set_position(godot::Vector2(car2dPos.x, car2dPos.y));

    // Attach to lane
    laneNode->add_child(carNode);
}

PackedVector2Array TrafficSim_GD::get_car_positions() {

    PackedVector2Array positions;

    const auto& cars = simulation.getCars();

    for (const auto& car : cars) {
        data::Vector2 carPos =
            simulation.get_position_on_lane_2d(
                car.laneId,
                car.position
            );

        UtilityFunctions::print(
            "Car: ", car.id,
            " Lane: ", car.laneId,
            " Distance: ", car.position,
            " X: ", carPos.x,
            " Y: ", carPos.y
        );

        positions.append(Vector2(carPos.x, carPos.y));

        UtilityFunctions::print(
            "ID:", car.id,
            " Lane:", car.laneId,
            " Distance:", car.position,
            " Position:", carPos.x, ", ", carPos.y
        );
    }

    return positions;
}

// [TODO/LEAVE OFF] : This should be authorative simulation authoring function from GODOT scene
void TrafficSim_GD::registerSceneToSimulation_2D() {
    // Clear cached data
    cellCachedLaneData_2D.clear();
    cachedCarNodes_2D.clear();
    laneNodes.clear();

    // Find all lane nodes
    godot::SceneTree* tree = get_tree();
    if (!tree) return;

    godot::Node* root = godot::Engine::get_singleton()->is_editor_hint()
        ? tree->get_edited_scene_root()
        : tree->get_current_scene();

    if (!root) {
        UtilityFunctions::push_warning("TrafficSim_GD: Could not find scene root!");
        return;
    }

    UtilityFunctions::print("Direct children of root:", root->get_child_count());
    
    // Pass 1: Build lanes from 'LaneNode's and project 'CarNode's onto them, upload initial car metadata + lane id and positioning authoring data to sim
    // Partition end/start points to a spatial grid cell for 2D, this should be done in pass 1 so pass 2 can then just loop these endpoints and check distance, then classify connections
    for (int i = 0; i < root->get_child_count(); i++) {
        godot::Node* child = root->get_child(i);

        godot::Variant laneID_variant = child->get("lane_id");
        if (laneID_variant.get_type() != Variant::NIL) {

            LaneNode_2D* lane = Object::cast_to<LaneNode_2D>(child);

            if (!lane) continue; // if not a LaneNode, continue

            uint32_t lane_id = (uint32_t)laneID_variant;

            Ref<Curve2D> curve = lane->get_curve();
            if (curve.is_null()) {
                continue;
            }

            PackedVector2Array points = curve->get_baked_points();
            PackedVector2Array simulation_points_godot;
            std::vector<data::Vector2> simulation_points_native;
            simulation_points_godot.resize(points.size());

            for (int p = 0; p < points.size(); ++p) {
                Vector2 pos = this->to_local(
                    lane->to_global(points[p])
                );

                // godot rendering geometry
                simulation_points_godot.set(p, pos);

                // native simulation points
                simulation_points_native.push_back({
                    pos.x,
                    pos.y
                });

                // Insert end point into spatial cell grid
                if (p == 0 || p == points.size() - 1) {
                    Partition_2D::CellCoord cell = Partition_2D::get_cell(pos);

                    uint32_t lane_id = (uint32_t)child->get("lane_id");
                    bool is_start = (p == 0);

                    cellCachedLaneData_2D[cell].endpoints.push_back(
                        Partition_2D::LaneEndPoint_2D{
                            .isStart = is_start,
                            .laneID = lane_id,
                            .pos = pos
                        }
                    );    

                    UtilityFunctions::print(
                        "Registered Lane Endpoint | Lane ID: ", (int)lane_id,
                        " | Type: ", is_start ? "START" : "END",
                        " | Cell: (", cell.x, ", ", cell.y, ")",
                        " | Position: (", pos.x, ", ", pos.y, ")"
                    );
                }
            }

            // Cache consecutive lane segments with stride of 4
            const int segmentStride = 4;
            int totalSegments = 0; 

            for (int p = 0; p < points.size() - 1; p += segmentStride) {

                int endIndex = std::min(
                    p + segmentStride,
                    (int)points.size() - 1
                );

                Vector2 start = simulation_points_godot[p];
                Vector2 end = simulation_points_godot[endIndex];

                cache_lane_segments(
                    lane_id,
                    start,
                    end
                );

                totalSegments++; 
            }

            UtilityFunctions::print("Total segments cached: ", totalSegments);

            // add lane to native sim
            simulation.addLane(lane_id, simulation_points_native);

            // COLLECT POINTERS FROM GODOT, STORE BAKED POINTS IN NATIVE C++ SIM
            // Cache lane node pointers in map by ID
            laneNodes[(uint32_t)child->get("lane_id")] = lane;

            // GODOT DEBUG :
            UtilityFunctions::print("Imported lane: ", lane->get_name());
            UtilityFunctions::print("Point count: ", simulation_points_godot.size());

            // Add cars: godot -> sim
            // CAR COUNT DEBUG:
            //UtilityFunctions::print("Lane total child count: ", lane->get_child_count());
            for (int j = 0; j < lane->get_child_count(); j++) {
                godot::Node* child = lane->get_child(j);

                godot::Variant carID_variant = child->get("car_id");
                if (carID_variant.get_type() != Variant::NIL) {
                    CarNode_2D* car = Object::cast_to<CarNode_2D>(child);

                    if (!car) {
                        continue;
                    }

                    // Convert the car's position into lane-local coordinates.
                    Vector2 local_pos = this->to_local(
                        car->get_global_position()
                    );
                    // convert to native simulation typed data
                    data::Vector3 local_pos_native = data::Vector3(
                        local_pos.x, local_pos.y, 0.0f
                    );

                    Partition_2D::CellCoord cell = Partition_2D::get_cell(local_pos);
                    cachedCarNodes_2D[cell].push_back(car);

                    double distance_along_lane = simulation.getLane(i)->distanceAlongLane(local_pos_native);
                    data::Vector3 point_on_lane = simulation.getLane(i)->positionAtDistance(distance_along_lane);

                    //Partition_2D::LaneProjection projection =
                    //    Partition_2D::LaneProjection::find_closest_lane_point(
                    //        local_pos,
                    //        simulation_points_godot
                    //    );

                    //float lane_position = projection.lane_position;

                    //// DEBUG: CAR => SEGMENT PROJECTION
                    //UtilityFunctions::print(
                    //    "Car projected onto lane | ",
                    //    "Lane Position: ", lane_position,
                    //    " | Distance Squared: ", projection.distance_squared,
                    //    " | Projected Point: ", projection.point
                    //);

                    car->set_global_position(
                        this->to_global(godot::Vector2(point_on_lane.x, point_on_lane.y))
                    );
                    data::Car simCar = data::Car(
                        j, i, 
                        distance_along_lane, 
                        car->get_initial_speed(), 
                        car->get_length(),
                        car->get_max_speed(), 
                        car->get_max_accel(),
                        car->get_safe_distance()
                    );

                    simulation.addCar(simCar);
                }
            }
        }
    } 

    // Pass 2: Run through spatial partition map of endpoints and classify end->start 'PointConnections'
    // Note: you will also have to find methods to classify parallel/range based merging(maybe add a merge threshold distance between lanes + min range they must be *roughly(no one wants to spend time adjusting lane angles precisely)* parallel for)
    // - also classify point to point merges(source lane end->target lane pos)
    // - and finally classify point to point diverges(source lane pos->target lane start)
    for (auto& [cell, cellData] : cellCachedLaneData_2D) {
        for (int i = 0; i < cellData.endpoints.size(); i++) {
            auto& endpoint = cellData.endpoints[i];

            if (endpoint.isStart) continue;

            Partition_2D::LaneEndPoint_2D* closestEnd = nullptr;
            float minDistance = std::numeric_limits<float>::max();

            auto searchCell = [&](auto& targetCellData) {
                for (auto& candidate : targetCellData.endpoints) {

                    // Only look for start points
                    if (!candidate.isStart)
                        continue;

                    // Don't match the endpoint to itself
                    if (endpoint.pos == candidate.pos)
                        continue;

                    float dx = endpoint.pos.x - candidate.pos.x;
                    float dy = endpoint.pos.y - candidate.pos.y;

                    float distance = dx * dx + dy * dy;

                    if (distance < minDistance) {
                        minDistance = distance;
                        closestEnd = &candidate;
                    }
                }
                };

            // 1. Search current cell
            searchCell(cellData);

            // 2. Search neighboring cells if no match found
            if (!closestEnd) {
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {

                        if (dx == 0 && dy == 0)
                            continue;

                        Partition_2D::CellCoord neighborCell{
                            cell.x + dx,
                            cell.y + dy
                        };

                        auto it = cellCachedLaneData_2D.find(neighborCell);

                        if (it != cellCachedLaneData_2D.end()) {
                            searchCell(it->second);
                        }
                    }
                }
            }

            if (closestEnd) {
                // Get signed angle between points 
                float dx = endpoint.pos.x - closestEnd->pos.x;
                float dy = endpoint.pos.y - closestEnd->pos.y;

                // ** note: because godot is y-down, when radians > 0 : angle is clockwise, not counter clockwise
                // can negate this if needed to send back to sim engine for connection data later
                float radians = std::atan2(dy, dx);

                // Create new connection and add to scene tree as child of endpoint.laneID lane(source/from lane)
                // Then, as usual upload to sim 'laneGraph' afterwards
                // Afterwards you should work on allowing manual connections(can check children of lane for ConnectionNodes, then verify validity of connection)
                // These manual connections should not be touched by re-baking simulation, if possible: add explicit script side(non-user editable) bool on ConnectionNode, which says whether the connection was generated or authored, 
                // then each re-bake, check generated connections against user-authored ones; if a generated point to point merge shares a target start point and source lane pos(within error) 
                ConnectionNode newConnection = {};
                newConnection.set_from_lane_id(endpoint.laneID);
                newConnection.set_to_lane_id(closestEnd->laneID);
                // converts radians -> degrees
                newConnection.set_angle(radians * (180 / MATH_PI));
                // sets endpoint lane and 1D position of endpoint 
                newConnection.set_source_lane_start(simulation.getLane(endpoint.laneID)->length());
                newConnection.set_source_lane_end(-1); // set to negative to indicate our connection source is a point, rather than a range

                data::Vector3 closestPointPos_vec3 = data::Vector3(
                    closestEnd->pos.x, 
                    closestEnd->pos.y, 
                    0.0f
                );
                newConnection.set_target_lane_start(simulation.getLane(closestEnd->laneID)->distanceAlongLane(closestPointPos_vec3));
                newConnection.set_target_lane_end(-1); // point -> point connection, target is a point as well as source

                newConnection.set
            }
        }
    }

    queue_redraw();
};

void TrafficSim_GD::cache_lane_segments(
    uint32_t laneID,
    const Vector2& start, // segment start point
    const Vector2& end // segment endpoint
) {
    Vector2 dir = end - start; // direction of segment

    float length = dir.length();

    if (length <= 0.0001f) {
        return; 
    }

    // sample segment at different intervals smaller than cell size
    float stepSize = Partition_2D::CELL_SIZE * 0.5f;

    int steps = std::max(
        1, (int)std::ceil(length / stepSize)
    );

    std::unordered_set<Partition_2D::CellCoord, 
        Partition_2D::CellCoordHash> visitedCells;

    for (int i = 0; i <= steps; i++) {
        float t = (float) i / steps;

        Vector2 pos = start.lerp(end, t);

        auto cell = Partition_2D::get_cell(pos);

        // if cell was already visited by this segment, we skip this step
        if (!visitedCells.insert(cell).second) {
            continue; 
        }

        //UtilityFunctions::print("LaneID of segment: ", laneID);
        //UtilityFunctions::print("Caching lane segment to cell: \n");
        //UtilityFunctions::print("x:", cell.x);
        //UtilityFunctions::print("y:", cell.y);
        //UtilityFunctions::print("Lane segment start: ", start);
        //UtilityFunctions::print("Lane segment end: ", end);

        // otherwise cache segment in cell grid
        cellCachedLaneData_2D[cell].segments.push_back(
            Partition_2D::LaneSegment_2D{
                .laneID = laneID, 
                .startPos = start, 
                .endPos = end
            }
        );
    }
}

void TrafficSim_GD::_physics_process(double delta) {
    static int frame = 0;

    if (frame++ % 60 == 0) {
        // CAR MOVEMENT/POSITIONING DEBUG
        //for (const auto& car : simulation.getCars()) {

        //    auto pos = simulation.get_position_on_lane_2d(
        //        car.laneId,
        //        car.position
        //    );

        //    auto stored = carGeometry[car.id];

        //    UtilityFunctions::print(
        //        "Car ID: ", car.id,
        //        " | Lane: ", car.laneId,
        //        " | Distance: ", car.position,
        //        " | Calculated: (", pos.x, ", ", pos.y, ")",
        //        " | Stored: (", stored.x, ", ", stored.y, ")"
        //    );
        //}

        //UtilityFunctions::print("----------------------------");
    }

    queue_redraw();
}

void TrafficSim_GD::_draw() {

    // DEBUG 2D CELL SIZE + VISUALIZE ENDPOINTS
    if (inDebug) {
        const float CELL_SIZE = 128.0f;

        // Draw grid in local coordinates.
        Vector2 viewport_size = get_viewport_rect().size;

        Color grid_color(0.2, 0.8, 1.0, 0.35);

        for (float x = 0; x < viewport_size.x; x += CELL_SIZE) {
            draw_line(
                Vector2(x, 0),
                Vector2(x, viewport_size.y),
                grid_color
            );
        }

        for (float y = 0; y < viewport_size.y; y += CELL_SIZE) {
            draw_line(
                Vector2(0, y),
                Vector2(viewport_size.x, y),
                grid_color
            );
        }

        // Draws lane endpoints
        for (const auto& [cell, laneData] : cellCachedLaneData_2D) {

            for (const auto& endpoint : laneData.endpoints) {

                Color color = endpoint.isStart
                    ? Color(0.0, 1.0, 0.0)
                    : Color(1.0, 0.3, 0.0);

                Vector2 local_endpoint(
                    endpoint.pos.x,
                    endpoint.pos.y
                );

                Vector2 global_endpoint = to_global(local_endpoint);

                //UtilityFunctions::print(
                //    "Endpoint local: ", local_endpoint,
                //    " | Endpoint global: ", global_endpoint
                //);

                // endpoints are red, start points are green
                draw_circle(
                    Vector2(endpoint.pos.x, endpoint.pos.y),
                    5.0f,
                    color
                );
            }
        }

        // Draws lanes
        Color lane_color(1.0f, 1.0f, 0.0f, 0.8f);
        const float LANE_WIDTH = 2.0f;

        for (const auto& [uint32_t, path] : laneNodes) {
            if (path == nullptr) {
                continue;
            }

            Ref<Curve2D> curve = path->get_curve();
            if (curve.is_null() || curve->get_point_count() < 2) {
                continue;
            }

            PackedVector2Array baked_points = curve->get_baked_points();
            if (baked_points.size() < 2) {
                continue;
            }

            PackedVector2Array local_points;
            local_points.resize(baked_points.size());

            // Write directly to the underlying array pointer to avoid reallocations
            Vector2* dst = local_points.ptrw();
            const Vector2* src = baked_points.ptr();

            for (int64_t i = 0; i < baked_points.size(); ++i) {
                dst[i] = to_local(path->to_global(src[i]));
            }

            draw_polyline(local_points, lane_color, LANE_WIDTH, true);
        }
    }
}