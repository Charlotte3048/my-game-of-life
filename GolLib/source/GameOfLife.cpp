#include "GameOfLife.h"

namespace gol {

GameOfLife::GameOfLife(const Grid& initialGrid) : currentGrid_(initialGrid) {
    // Copy the initial grid to currentGrid_
}

void GameOfLife::takeStep() {
    // Create a new grid for the next state with the same dimensions
    Grid nextGrid(currentGrid_.getRows(), currentGrid_.getCols());

    // Iterate over each cell in the current grid
    for (size_t row = 0; row < currentGrid_.getRows(); ++row) {
        for (size_t col = 0; col < currentGrid_.getCols(); ++col) {
            // Count the number of alive neighbors
            size_t aliveNeighbors = currentGrid_.countAliveNeighbours(row, col);

            // Get the current state of the cell
            bool isAlive = currentGrid_.getCell(row, col);

            // Apply the Game of Life rules
            if (isAlive) {
                // Rule 2: A live cell with 2 or 3 live neighbors stays alive
                if (aliveNeighbors == 2 || aliveNeighbors == 3) {
                    nextGrid.setCell(row, col, true);
                }
                // Rule 3: A live cell with < 2 or > 3 live neighbors dies
                else {
                    nextGrid.setCell(row, col, false);
                }
            } else {
                // Rule 1: A dead cell with exactly 3 live neighbors becomes alive
                if (aliveNeighbors == 3) {
                    nextGrid.setCell(row, col, true);
                }
                // Otherwise, it stays dead
            }
        }
    }
    // Update the current grid to the next state
    currentGrid_ = nextGrid;
}

void GameOfLife::printGrid() const {
    currentGrid_.printGrid();
    // Add a delimiter to separate iterations
    std::cout << "----------\n";
}

const Grid& GameOfLife::getGrid() const {
    return currentGrid_;
}

} // namespace gol