#include "Turtle.hpp"
#include <cmath>
#include <numbers>

// Constructor
Turtle::Turtle() : x_(START_X), y_(START_Y), angle_(START_ANGLE) {
    // std::vector and std::unordered_map are default-initialized empty.
}

// Helper function to handle trigonometry and movement memory
void Turtle::advance(double distance) {
    // Convert current angle from degrees to radians for cmath functions
    double radians = angle_ * (std::numbers::pi / 180.0);
    
    // Calculate new coordinates using standard trigonometry
    double new_x = x_ + (distance * std::cos(radians));
    double new_y = y_ + (distance * std::sin(radians));
    
    // Create the geometric segment representing this movement
    Segment current_segment{{x_, y_}, {new_x, new_y}};
    
    // Save to history and increment the visit counter
    path_history_.push_back(current_segment);
    segment_visits_[current_segment]++;
    
    // Update the drone's actual position
    x_ = new_x;
    y_ = new_y;
}

// Main execution function
void Turtle::move(char command) {
    switch (command) {
        case 'A':
            advance(1.0);    // Move forward
            break;
        case 'B':
            advance(-1.0);   // Move backward
            break;
        case 'C':
            advance(1.0);      // Advance first...
            angle_ += 90.0;   // ...then turn left.
            break;
        case 'D':
            advance(-1.0);    // ...then turn right.
            angle_ -= 90.0;   // ...then turn right.
            break;
        case 'E':
            angle_ += 45.0;   // Turn left without moving
            break;
        case 'F':
            angle_ -= 45.0;   // Turn right without moving
            break;
        default:
            // Ignore any symbol that is not in our movement alphabet
            break;
    }
    
    // Normalize the angle to keep it cleanly between 0 and 359.9 degrees
    angle_ = std::fmod(angle_, 360.0);
    if (angle_ < 0.0) {
        angle_ += 360.0;
    }
}

// Real-time violation detector (O(1) complexity)
bool Turtle::isValid() const noexcept {
    // Constraint 1: The trajectory must remain completely inside the 100x100 grid.
    if (x_ < 0.0 || x_ > GRID_SIZE || y_ < 0.0 || y_ > GRID_SIZE) {
        return false; 
    }
    
    // Constraint 2: No segment can be traversed more than twice.
    if (!path_history_.empty()) {
        const Segment& last_segment = path_history_.back();
        
        // We only need to check the exact segment we just drew
        auto it = segment_visits_.find(last_segment);
        if (it != segment_visits_.end() && it->second > 2) {
            return false;
        }
    }
    
    // If it survives the checks, the state is valid
    return true;
}

// Getter for the final visualization
const std::vector<Segment>& Turtle::getPath() const noexcept {
    return path_history_;
}