#include "LSystem.hpp"
#include <stdexcept>
#include <utility>

// Constructor
LSystem::LSystem(std::string axiom, std::unordered_map<char, std::string> rules): axiom_(std::move(axiom)), rules_(std::move(rules)) {
    
    // Safety check matching the mandatory parameters of the project
    if (axiom_.empty() || axiom_[0] != 'A') {
        throw std::invalid_argument("The initial axiom must start with 'A'.");
    }
}

// Main generator function
std::string LSystem::generate(std::uint32_t iterations) const {
    // We start with the axiom as the initial string
    std::string current = axiom_;

    // Outer loop for the number of iterations
    for (std::uint32_t i = 0; i < iterations; ++i) {
        std::string next_string;
        
        // Memory optimization: Pre-allocate space assuming the string grows
        // significantly in each iteration to avoid constant reallocation.
        next_string.reserve(current.length() * 3); 

        // Inner loop: Read each symbol in the current string
        for (char c : current) {
            // Search for the symbol in the rules map
            auto it = rules_.find(c); //Pointer to the pair in the map
            
            if (it != rules_.end()) {
                // If a rule exists, append the replacement string
                next_string += it->second;
            } else {
                // If no rule exists, keep the original character
                next_string += c;
            }
        }
        
        // The new string becomes the current string for the next iteration
        // std::move transfers ownership without copying data, saving memory.
        current = std::move(next_string);
    }

    // Return the final massive string
    return current;
}

// Getters
const std::string& LSystem::getAxiom() const noexcept {
    return axiom_;
}

const std::unordered_map<char, std::string>& LSystem::getRules() const noexcept {
    return rules_;
}