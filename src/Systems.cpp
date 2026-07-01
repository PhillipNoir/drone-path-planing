#include "Systems.hpp"

LSystem createSystem1() {
    // Strategy 1: Orthogonal exploration (90-degree turns).
    // Uses 4 distinct symbols: A, C, D, E
    return LSystem("A", {
        {'A', "A C A D A"}, // Move forward and create a zig-zag base
        {'C', "E C"}        // Inject a 45-degree turn before some 90-degree turns
    });
}

LSystem createSystem2() {
    // Strategy 2: Angular spread (45-degree turns) with backtracking elements.
    // Uses 4 distinct symbols: A, E, F, B
    return LSystem("A", {
        {'A', "A E A F A"}, // Forward movement with 45-degree spreading
        {'E', "B E"}        // Force a slight step back before turning left
    });
}

LSystem createSystem3() {
    // Strategy 3: Mixed hybrid approach for maximum density.
    // Uses 5 distinct symbols: A, C, D, E, F
    return LSystem("A", {
        {'A', "A C A F A"},
        {'C', "D A E"}      
    });
}