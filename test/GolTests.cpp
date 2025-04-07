#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include "GolGrid.h"
#include "GameOfLife.h"
#include <set>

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

// 4.2

// 5.1
// 5.1: Unit tests for GoLStillLifeFinder
// Test evolving a grid and checking if it is a still life
TEST_CASE("GoLStillLifeFinder: Evolving a grid and checking if it is a still life", "[GoLStillLifeFinder]") {
  // Test 1: A known still life (2x2 block)
  SECTION("2x2 block should be a still life") {
      Grid grid(4, 4);
      grid.setCell(1, 1, true);
      grid.setCell(1, 2, true);
      grid.setCell(2, 1, true);
      grid.setCell(2, 2, true);

      GameOfLife game(grid);
      Grid current = game.getGrid();
      game.takeStep();
      Grid next = game.getGrid();
      REQUIRE(current.isEqual(next) == true); // The entire grid should be unchanged
  }

  // Test 2: A non-still life (glider)
  SECTION("Glider should not be a still life") {
      Grid grid(5, 5);
      // Set up a glider
      grid.setCell(1, 2, true);
      grid.setCell(2, 3, true);
      grid.setCell(3, 1, true);
      grid.setCell(3, 2, true);
      grid.setCell(3, 3, true);

      GameOfLife game(grid);
      Grid current = game.getGrid();
      game.takeStep();
      Grid next = game.getGrid();
      REQUIRE_FALSE(current.isEqual(next) == true); // The entire grid should change
  }

  // Test 3: All-dead grid (edge case)
  SECTION("All-dead grid should be a still life") {
      Grid grid(3, 3); // All cells are dead (false)
      GameOfLife game(grid);
      Grid current = game.getGrid();
      game.takeStep();
      Grid next = game.getGrid();
      REQUIRE(current.isEqual(next) == true); // The entire grid should be unchanged
  }

  // Test 4: Single live cell (failure case)
  SECTION("Single live cell should not be a still life") {
      Grid grid(3, 3);
      grid.setCell(1, 1, true); // Single live cell
      GameOfLife game(grid);
      Grid current = game.getGrid();
      game.takeStep();
      Grid next = game.getGrid();
      REQUIRE_FALSE(current.isEqual(next) == true); // The entire grid should change (cell dies)
  }

  // Test 5: All-live grid (edge case)
  SECTION("All-live grid should not be a still life") {
      Grid grid(3, 3);
      for (int r = 0; r < 3; r++) {
          for (int c = 0; c < 3; c++) {
              grid.setCell(r, c, true);
          }
      }
      GameOfLife game(grid);
      Grid current = game.getGrid();
      game.takeStep();
      Grid next = game.getGrid();
      REQUIRE_FALSE(current.isEqual(next) == true); // The entire grid should change (most cells die)
  }
}

// Test checking uniqueness of found still lifes
TEST_CASE("GoLStillLifeFinder: Checking that a found still life is unique", "[GoLStillLifeFinder]") {
  std::set<std::string> unique_still_lifes;

  // Helper function to convert Grid to string (mimicking GoLStillLifeFinder's toString)
  auto gridToString = [](const Grid& grid) {
      std::string s;
      for (int r = 0; r < grid.getRows(); r++) {
          for (int c = 0; c < grid.getCols(); c++) {
              s += grid.getCell(r, c) ? 'o' : '-';
          }
      }
      return s;
  };

  // Test 1: Add a still life (2x2 block)
  SECTION("First still life should be unique") {
      Grid grid(4, 4);
      grid.setCell(1, 1, true);
      grid.setCell(1, 2, true);
      grid.setCell(2, 1, true);
      grid.setCell(2, 2, true);

      std::string grid_str = gridToString(grid);
      auto result = unique_still_lifes.insert(grid_str);
      REQUIRE(result.second == true); // Should be inserted (unique)
      REQUIRE(unique_still_lifes.size() == 1);
  }

  // Test 2: Add the same still life (should not be unique)
  SECTION("Duplicate still life should not be unique") {
      Grid grid1(4, 4);
      grid1.setCell(1, 1, true);
      grid1.setCell(1, 2, true);
      grid1.setCell(2, 1, true);
      grid1.setCell(2, 2, true);
      unique_still_lifes.insert(gridToString(grid1));

      Grid grid2(4, 4);
      grid2.setCell(1, 1, true);
      grid2.setCell(1, 2, true);
      grid2.setCell(2, 1, true);
      grid2.setCell(2, 2, true);

      auto result = unique_still_lifes.insert(gridToString(grid2));
      REQUIRE(result.second == false); // Should not be inserted (not unique)
      REQUIRE(unique_still_lifes.size() == 1);
  }

  // Test 3: Add a different still life (all-dead grid)
  SECTION("Different still life should be unique") {
      Grid grid1(4, 4);
      grid1.setCell(1, 1, true);
      grid1.setCell(1, 2, true);
      grid1.setCell(2, 1, true);
      grid1.setCell(2, 2, true);
      unique_still_lifes.insert(gridToString(grid1));

      Grid grid2(4, 4); // All-dead grid
      auto result = unique_still_lifes.insert(gridToString(grid2));
      REQUIRE(result.second == true); // Should be inserted (unique)
      REQUIRE(unique_still_lifes.size() == 2);
  }

  // Test 4: Add a still life with same pattern in a different position
  SECTION("Same pattern in different position should not be unique (if entire grid is compared)") {
      Grid grid1(4, 4);
      grid1.setCell(1, 1, true);
      grid1.setCell(1, 2, true);
      grid1.setCell(2, 1, true);
      grid1.setCell(2, 2, true);
      unique_still_lifes.insert(gridToString(grid1));

      Grid grid2(4, 4);
      grid2.setCell(0, 0, true);
      grid2.setCell(0, 1, true);
      grid2.setCell(1, 0, true);
      grid2.setCell(1, 1, true);

      auto result = unique_still_lifes.insert(gridToString(grid2));
      REQUIRE(result.second == true); // Should be inserted (different entire grid state)
      REQUIRE(unique_still_lifes.size() == 2);
  }

}