#pragma once

#include <vector>
#include <unordered_map>
#include <functional>
#include <cmath>
#include <string>

/**
 * @file Turtle.hpp
 * @brief Definition of the Turtle graphic interpreter and state manager.
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 2026-06-29
 */

/**
 * @struct Point
 * @brief Represents a 2D coordinate in the grid.
 */
struct Point {
    double x;
    double y;

    // Equality operator with an epsilon to handle floating-point inaccuracies
    bool operator==(const Point& other) const {
        constexpr double EPSILON = 0.001;
        return std::abs(x - other.x) < EPSILON && std::abs(y - other.y) < EPSILON;
    }
};

/**
 * @struct Segment
 * @brief Represents a line drawn between two points.
 */
struct Segment {
    Point p1;
    Point p2;

    // Ensures that drawing A->B is evaluated identically to drawing B->A
    bool operator==(const Segment& other) const {
        return (p1 == other.p1 && p2 == other.p2) || (p1 == other.p2 && p2 == other.p1);
    }
};

/**
 * @struct SegmentHash
 * @brief Custom hash function for the Segment struct to use in unordered_map.
 */
struct SegmentHash {
    std::size_t operator()(const Segment& seg) const {
        // Round to 3 decimal places to ensure stable hashing despite float math
        auto hash_point = [](const Point& p) {
            std::size_t h1 = std::hash<long long>()(std::round(p.x * 1000.0));
            std::size_t h2 = std::hash<long long>()(std::round(p.y * 1000.0));
            return h1 ^ (h2 << 1);
        };
        // Symmetric hash (addition) so A->B and B->A produce the exact same hash
        return hash_point(seg.p1) + hash_point(seg.p2); 
    }
};

/**
 * @class Turtle
 * @brief Interprets L-System symbols and manages the state/constraints of the drone.
 */
class Turtle {
public:
    static constexpr double GRID_SIZE = 100.0;         ///< 100x100 grid limit
    static constexpr double START_X = 50.0;            ///< Center X
    static constexpr double START_Y = 50.0;            ///< Center Y
    static constexpr double START_ANGLE = 0.0;         ///< 0 degrees (East)

    /**
     * @brief Initializes the turtle at the starting position and angle.
     */
    Turtle();

    /**
     * @brief Executes a single instruction and updates the drone's position/angle.
     * @param command The symbol from the L-System (A, B, C, D, E, F).
     */
    void move(char command);

    /**
     * @brief Checks if the current state of the turtle violates any rules.
     * @return true if the state is strictly within the 100x100 grid and no segment 
     * is traversed more than twice. False otherwise.
     */
    [[nodiscard]] bool isValid() const noexcept;

    /**
     * @brief Retrieves the visual path history for rendering.
     * @return const std::vector<Segment>& A list of all lines drawn so far.
     */
    [[nodiscard]] const std::vector<Segment>& getPath() const noexcept;

private:
    double x_;
    double y_;
    double angle_; ///< Orientation in degrees

    std::vector<Segment> path_history_; ///< Chronological order of lines drawn
    
    // Hash map to quickly count how many times a segment has been traversed
    std::unordered_map<Segment, int, SegmentHash> segment_visits_;

    // Helper functions for movement math
    void advance(double distance);
};