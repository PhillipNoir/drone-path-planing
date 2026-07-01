#pragma once

#include "LSystem.hpp"

/**
 * @file systems.hpp
 * @brief Factory functions to generate the three required L-Systems for the drone paths.
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 2026-06-29
 */

/**
 * @brief Creates and returns the first L-System design.
 * @return LSystem Configured with its specific axiom and rules.
 */
[[nodiscard]] LSystem createSystem1();

/**
 * @brief Creates and returns the second L-System design.
 * @return LSystem Configured with its specific axiom and rules.
 */
[[nodiscard]] LSystem createSystem2();

/**
 * @brief Creates and returns the third L-System design.
 * @return LSystem Configured with its specific axiom and rules.
 */
[[nodiscard]] LSystem createSystem3();