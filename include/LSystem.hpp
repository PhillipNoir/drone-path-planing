#pragma once

#include <string>
#include <unordered_map>
#include <cstdint>

/**
 * @file LSystem.hpp
 * @brief Definition of the LSystem class for formal grammar generation.
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 2026-06-29
 */

/**
 * @class LSystem
 * @brief A generator for Lindenmayer Systems (L-Systems).
 * This class handles the initialization of an axiom and the iterative 
 * application of production rules to generate complex string sequences.
 * It is designed to provide the core trajectory instructions for a turtle graphic.
 */
class LSystem {
public:
    /**
     * @brief Constructs an L-System with a given axiom and a set of rules.
     * @param axiom The initial string state. For this project, it must start with 'A'.
     * @param rules A hash map where the key is the character to be replaced, 
     * and the value is the replacement string. Must contain at least 
     * four distinct symbols from the allowed alphabet.
     */
    LSystem(std::string axiom, std::unordered_map<char, std::string> rules);

    /**
     * @brief Generates the final L-System string after a specific number of iterations.
     * Applies the production rules to the axiom iteratively. If a character in the 
     * current string does not have a corresponding rule, it is carried over to the 
     * next iteration unchanged.
     * [[nodiscard]] ensures the compiler throws a warning if the generated string 
     * is not captured by a variable.
     * @param iterations The number of times the production rules will be applied.
     * @return std::string The fully expanded string containing the turtle instructions.
     */
    [[nodiscard]] std::string generate(std::uint32_t iterations) const;

    /**
     * @brief Retrieves the current axiom of the L-System.
     * @return const std::string& A constant reference to the axiom string.
     */
    [[nodiscard]] const std::string& getAxiom() const noexcept;

    /**
     * @brief Retrieves the current production rules of the L-System.
     * @return const std::unordered_map<char, std::string>& A constant reference to the rules map.
     */
    [[nodiscard]] const std::unordered_map<char, std::string>& getRules() const noexcept;

private:
    std::string axiom_;                                ///< The initial string (seed) of the system.
    std::unordered_map<char, std::string> rules_;      ///< Dictionary mapping characters to their production strings.
};