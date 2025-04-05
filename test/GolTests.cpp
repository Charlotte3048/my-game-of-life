#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include "GolGrid.h"

using namespace Catch::Matchers;
using namespace gol;

// 1.1
TEST_CASE("Grid instantiation and basic operations", "[Grid]") {
    Grid grid(5, 5);
    REQUIRE(grid.getRows() == 5);
    REQUIRE(grid.getCols() == 5);
    REQUIRE(grid.countAliveCells() == 0);

    grid.setCell(1, 1, true);
    grid.setCell(1, 2, true);
    grid.setCell(3, 1, true);
    grid.setCell(3, 2, true);
    REQUIRE(grid.getCell(1, 1) == true);
    REQUIRE(grid.getCell(1, 2) == true);
    REQUIRE(grid.getCell(0, 0) == false);

    REQUIRE(grid.countAliveCells() == 4);

    Grid grid2(5, 5);
    grid2.setCell(1, 1, true);
    grid2.setCell(1, 2, true);
    grid2.setCell(3, 1, true);
    grid2.setCell(3, 2, true);
    REQUIRE(grid.isEqual(grid2) == true);

    Grid grid3(5, 5);
    REQUIRE(grid.isEqual(grid3) == false);

    REQUIRE_THROWS(grid.getCell(5, 0));
    REQUIRE_THROWS(grid.setCell(0, 5, true));
}

// 1.2
TEST_CASE("Grid random initialization", "[Grid]") {
    Grid grid(5, 5, 5, 42);
    REQUIRE(grid.countAliveCells() == 5);

    REQUIRE_THROWS(Grid(5, 5, 26));

    Grid grid1(5, 5, 5, 42);
    Grid grid2(5, 5, 5, 42);
    Grid grid3(5, 5, 5, 43);
    REQUIRE(grid1.isEqual(grid2) == true);
    REQUIRE(grid1.isEqual(grid3) == false);
}

// 1.3
TEST_CASE("Grid initialization from file", "[Grid]") {

    // Test 2: Load a provided file (e.g., glider.txt)
    Grid gridGlider("test/data/glider.txt");
    // You can add more specific checks based on glider.txt content

    // Test 3: Non-existent file should throw an exception
    REQUIRE_THROWS(Grid("test/data/nonexistent.txt"));

    // Test 4: Invalid file format (create a temporary invalid file)
    std::ofstream out("test/data/invalid.txt");
    out << "- x -" << std::endl;  // 'x' is an invalid character
    out << "- - -" << std::endl;
    out.close();
    REQUIRE_THROWS(Grid("test/data/invalid.txt"));

    // Test 5: Inconsistent columns (create a temporary file with inconsistent columns)
    std::ofstream out2("test/data/inconsistent.txt");
    out2 << "- - -" << std::endl;
    out2 << "- -" << std::endl;  // Fewer columns than the first row
    out2.close();
    REQUIRE_THROWS(Grid("test/data/inconsistent.txt"));
}