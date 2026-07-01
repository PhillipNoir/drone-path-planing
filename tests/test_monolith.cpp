#include <gtest/gtest.h>
#include <fstream>
#include <chrono>
#include <iostream>
#include <format>


#include "Systems.hpp"
#include "Backtracking.hpp"
#include "Turtle.hpp"

/**
 * @brief Auxiliary function to export the path to a CSV for the Python script.
 */
void exportToCSV(const std::vector<Segment>& path, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        FAIL() << "Could not open file for exporting data to Python.";
    }

    // CSV Header
    file << "x1,y1,x2,y2\n";

    // Write each segment of the path
    for (const auto& segment : path) {
        // Round to 3 decimals to avoid precision problems in Python
        file << std::format("{:.3f},{:.3f},{:.3f},{:.3f}\n", 
                            segment.p1.x, segment.p1.y, 
                            segment.p2.x, segment.p2.y);
    }
    
    file.close();
}

// =========================================================================
// ALGORITHMIC TESTS (Validating Logic and Rules)
// =========================================================================

TEST(AlgorithmicTests, LSystemAxiomAndRulesValid) {
    LSystem sys1 = createSystem1();
    EXPECT_EQ(sys1.getAxiom(), "A");
    
    // Verify that the rule A exists and is the expected one
    auto rules = sys1.getRules();
    ASSERT_TRUE(rules.find('A') != rules.end());
    EXPECT_EQ(rules.at('A'), "A C A D A");
}

TEST(AlgorithmicTests, TurtleBoundaryValidation) {
    Turtle t;
    // Force the turtle to go off the 100x100 board
    for(int i = 0; i < 60; ++i) {
        t.move('A'); 
    }
    // Started at 50, moved 60 to the east. X = 110. Should be invalid.
    EXPECT_FALSE(t.isValid());
}

// =========================================================================
// PERFORMANCE AND EXPORT TESTS (Total Integration)
// =========================================================================

TEST(PerformanceTests, CompareAllSystems_Level5) {
    // 1. Instantiate the three systems
    LSystem sys1 = createSystem1();
    LSystem sys2 = createSystem2();
    LSystem sys3 = createSystem3();

    // 2. Create a lambda function to automate the experiment for each system
    auto runExperiment = [](const LSystem& system, const std::string& name) {
        std::cout << "\n--- Executing Experiment: " << name << " ---\n";
        
        Backtracking engine;
        Turtle initial_state;

        // Measure the generator
        auto start_gen = std::chrono::high_resolution_clock::now();
        std::string commands = system.generate(5); 
        auto end_gen = std::chrono::high_resolution_clock::now();
        
        auto duration_gen = std::chrono::duration_cast<std::chrono::microseconds>(end_gen - start_gen);
        std::cout << "[ PERF ] L-System Generation: " << duration_gen.count() << " us. Length: " << commands.length() << " chars\n";

        // Measure the Backtracking
        auto start_bt = std::chrono::high_resolution_clock::now();
        engine.computeValidRoute(initial_state, commands);
        auto end_bt = std::chrono::high_resolution_clock::now();

        auto duration_bt = std::chrono::duration_cast<std::chrono::microseconds>(end_bt - start_bt);
        std::cout << "[ PERF ] Backtracking DFS: " << duration_bt.count() << " us.\n";

        // Results and export
        const Turtle& best = engine.getBestTurtle();
        std::size_t lines_drawn = best.getPath().size();
        
        EXPECT_TRUE(best.isValid());
        std::cout << "[ INFO ] " << name << " achieved drawing " << lines_drawn << " valid segments.\n";
        
        std::string filename = "output_" + name + "_l5.csv";
        std::cout << "[ INFO ] Exporting to " << filename << "...\n";
        exportToCSV(best.getPath(), filename);
    };

    // 3. Execute the race
    runExperiment(sys1, "sys1");
    runExperiment(sys2, "sys2");
    runExperiment(sys3, "sys3");
}

// Entry point for GTest
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}