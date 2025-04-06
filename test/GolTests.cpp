#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include "GolGrid.h"
#include "GameOfLife.h"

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

    // Load a provided file
    Grid gridGlider("test/data/glider.txt");

    // Non-existent file should throw an exception
    REQUIRE_THROWS(Grid("test/data/nonexistent.txt"));

    // Invalid file format 
    std::ofstream out("test/data/invalid.txt");
    out << "- x -" << std::endl;  // 'x' is an invalid character
    out << "- - -" << std::endl;
    out.close();
    REQUIRE_THROWS(Grid("test/data/invalid.txt"));

    // Inconsistent columns (create a temporary file with inconsistent columns)
    std::ofstream out2("test/data/inconsistent.txt");
    out2 << "- - -" << std::endl;
    out2 << "- -" << std::endl;  // Fewer columns than the first row
    out2.close();
    REQUIRE_THROWS(Grid("test/data/inconsistent.txt"));
}

// 1.4
TEST_CASE("Grid count alive neighbours", "[Grid]") {
  // Center cell with 3 alive neighbours 
  Grid grid(5, 5);
  grid.setCell(1, 2, true);  
  grid.setCell(2, 1, true);  
  grid.setCell(3, 1, true);  
  // - - - - -
  // - - o - -
  // - o - - - 
  // - o - - -
  // - - - - -
  REQUIRE(grid.countAliveNeighbours(2, 1) == 2);
  REQUIRE(grid.countAliveNeighbours(2, 0) == 2);

  // Cell with no alive neighbours
  Grid emptyGrid(3, 3);
  REQUIRE(emptyGrid.countAliveNeighbours(1, 1) == 0);

  // Corner cell with 2 alive neighbours
  Grid cornerGrid(3, 3);
  cornerGrid.setCell(0, 1, true);  
  cornerGrid.setCell(1, 0, true);  
  cornerGrid.setCell(1, 1, true);  
  // - o -
  // o o -
  // - - -
  REQUIRE(cornerGrid.countAliveNeighbours(0, 0) == 3);

  // Invalid position should throw an exception
  REQUIRE_THROWS(grid.countAliveNeighbours(5, 0));
  REQUIRE_THROWS(grid.countAliveNeighbours(0, 5));
}


// 2.1
TEST_CASE("Game of Life simulation", "[GameOfLife]") {
  // Blinker pattern (oscillator with period 2)
  // - - -
  // o o o
  // - - -
  Grid blinker(3, 3);
  blinker.setCell(1, 0, true);
  blinker.setCell(1, 1, true);
  blinker.setCell(1, 2, true);

  GameOfLife game(blinker);
  game.printGrid();  

  // After one step, the blinker should become:
  // - o -
  // - o -
  // - o -
  game.takeStep();
  Grid expectedBlinkerStep1(3, 3);
  expectedBlinkerStep1.setCell(0, 1, true);
  expectedBlinkerStep1.setCell(1, 1, true);
  expectedBlinkerStep1.setCell(2, 1, true);
  REQUIRE(game.getGrid().isEqual(expectedBlinkerStep1) == true);

  // After another step, it should return to the original state
  game.takeStep();
  REQUIRE(game.getGrid().isEqual(blinker) == true);

  // Still life (block pattern)
  // Initial state:
  // o o -
  // o o -
  // - - -
  Grid block(3, 3);
  block.setCell(0, 0, true);
  block.setCell(0, 1, true);
  block.setCell(1, 0, true);
  block.setCell(1, 1, true);

  GameOfLife gameBlock(block);
  gameBlock.takeStep();
  REQUIRE(gameBlock.getGrid().isEqual(block) == true);  // Block should remain unchanged
}