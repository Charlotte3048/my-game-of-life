#ifndef GameOfLife_h
#define GameOfLife_h

#include "GolGrid.h"

namespace gol {

class GameOfLife {
public:
    // Constructor: Initialize with a pre-initialized Grid
    GameOfLife(const Grid& initialGrid);

    // Apply one step of the Game of Life rules to update the grid
    void takeStep();

    // Print the current grid to the screen
    void printGrid() const;

    // Get the current grid (for testing purposes)
    const Grid& getGrid() const;

private:
    Grid currentGrid_;  // The current state of the grid
};

} // namespace gol

#endif