#include "Backtracking.hpp"

// Constructor
Backtracking::Backtracking() : max_commands_executed_(0) {
    // best_turtle_ auto initialized with Turtle's default constructor
}

// Public entry point
void Backtracking::computeValidRoute(const Turtle& initial_turtle, const std::string& commands) {
    // Reset metrics in case user reuses the same Backtracking instance
    best_turtle_ = initial_turtle;
    max_commands_executed_ = 0;

    // Start recursive engine
    if (!commands.empty()) {
        explore(initial_turtle, commands, 0);
    }
}

// The main engine of Backtracking (Depth First Search)
void Backtracking::explore(Turtle current_turtle, const std::string& commands, std::size_t index) {
    // 1. Update the best route found so far
    // Use the size of the history to know which turtle has managed to draw the most valid lines.
    if (current_turtle.getPath().size() > best_turtle_.getPath().size()) {
        best_turtle_ = current_turtle;
        max_commands_executed_ = index;
    }

    // 2. Base Case: If we have read the entire string, the recursion ends.
    if (index >= commands.length()) {
        return;
    }

    // 3. Save the current state (The backup)
    // Make a local copy of the turtle. If the movement fails, this copy is discarded 
    // and our original 'current_turtle' remains intact.
    Turtle attempted_turtle = current_turtle;
    
    // 4. Execute the next movement
    attempted_turtle.move(commands[index]);

    // 5. Validate and branch
    if (attempted_turtle.isValid()) {
        // SUCCESS: The movement respects the rules of the board and the visits.
        // We commit to this path and advance to the next character.
        explore(attempted_turtle, commands, index + 1);
    } else {
        // FAILURE: The drone went off the map or passed over the same line for the third time.
        // BACKTRACKING: We prune this branch. Abandon 'attempted_turtle' and continue 
        // processing the rest of the string using 'current_turtle' saved in step 3.
        // Basically, we ignore the invalid command and try the next one.
        explore(current_turtle, commands, index + 1);
    }
}

// Getter to recover the winning turtle
const Turtle& Backtracking::getBestTurtle() const noexcept {
    return best_turtle_;
}