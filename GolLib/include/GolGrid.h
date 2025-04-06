#ifndef golGrid_h
#define golGrid_h

#include <vector>
#include <iostream>
#include <stdexcept>
#include <random>
#include <fstream>  // For file input/output
#include <sstream>  // For string stream to parse file lines
#include <string>   // For std::string

namespace gol {

class Grid {
public:
    // Constructor: Initialize a grid with all cells dead
    Grid(size_t rows, size_t cols) : rows_(rows), cols_(cols), grid_(rows * cols, false) {}

    // Constructor: Initialize a grid with a specified number of random alive cells
    Grid(size_t rows, size_t cols, size_t numAliveCells, unsigned int seed = std::random_device{}())
        : rows_(rows), cols_(cols), grid_(rows * cols, false) {
        if (numAliveCells > rows * cols) {
            throw std::invalid_argument("Number of alive cells cannot exceed total number of cells");
        }

        // Use Mersenne Twister random number generator
        std::mt19937 gen(seed);
        std::uniform_int_distribution<size_t> rowDist(0, rows_ - 1);
        std::uniform_int_distribution<size_t> colDist(0, cols_ - 1);

        // Randomly set numAliveCells cells to alive
        size_t placed = 0;
        while (placed < numAliveCells) {
            size_t row = rowDist(gen);
            size_t col = colDist(gen);
            if (!getCell(row, col)) {  // If the cell is not already alive
                setCell(row, col, true);
                ++placed;
            }
        }
    }

    // Constructor: Initialize a grid from a file
    Grid(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filename);
        }

        std::vector<std::vector<bool>> tempGrid;
        std::string line;
        size_t numCols = 0;
        bool firstLine = true;

        // Read the file line by line
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::vector<bool> row;
            std::string cell;

            // Parse each cell in the line
            while (iss >> cell) {
                if (cell == "o") {
                    row.push_back(true);  // Alive cell
                } else if (cell == "-") {
                    row.push_back(false);  // Dead cell
                } else {
                    file.close();
                    throw std::runtime_error("Invalid character in file: " + cell);
                }
            }

            // Check if the number of columns is consistent across rows
            if (firstLine) {
                numCols = row.size();
                firstLine = false;
            } else if (row.size() != numCols) {
                file.close();
                throw std::runtime_error("Inconsistent number of columns in file");
            }

            tempGrid.push_back(row);
        }

        file.close();

        if (tempGrid.empty()) {
            throw std::runtime_error("File is empty: " + filename);
        }

        // Set the grid dimensions
        rows_ = tempGrid.size();
        cols_ = numCols;
        grid_.resize(rows_ * cols_);

        // Copy the temporary grid to the internal grid
        for (size_t row = 0; row < rows_; ++row) {
            for (size_t col = 0; col < cols_; ++col) {
                setCell(row, col, tempGrid[row][col]);
            }
        }
    }

    // Print the grid to the screen
    void printGrid() const {
        for (size_t row = 0; row < rows_; ++row) {
            for (size_t col = 0; col < cols_; ++col) {
                std::cout << (getCell(row, col) ? 'o' : '-') << ' ';
            }
            std::cout << '\n';
        }
        std::cout << std::endl;
    }

    // Get the state of a specific cell
    bool getCell(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }
        return grid_[row * cols_ + col];
    }

    // Set the state of a specific cell
    void setCell(size_t row, size_t col, bool state) {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }
        grid_[row * cols_ + col] = state;
    }

    // Count the total number of alive cells
    size_t countAliveCells() const {
        size_t count = 0;
        for (bool cell : grid_) {
            if (cell) ++count;
        }
        return count;
    }

    // Check if two grids are equal
    bool isEqual(const Grid& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            return false;
        }
        return grid_ == other.grid_;
    }

    // Get the number of rows
    size_t getRows() const { return rows_; }

    // Get the number of columns
    size_t getCols() const { return cols_; }

    // Count the number of alive neighbours for a cell at (row, col)
    size_t countAliveNeighbours(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }

        size_t count = 0;
        // Check all 8 neighbouring positions
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) {
                    continue;  // Skip the cell itself
                }
                int newRow = static_cast<int>(row) + dr;
                int newCol = static_cast<int>(col) + dc;
                // Only count if the position is within the grid bounds
                if (newRow >= 0 && newRow < static_cast<int>(rows_) &&
                    newCol >= 0 && newCol < static_cast<int>(cols_)) {
                    if (getCell(newRow, newCol)) {
                        ++count;
                    }
                }
            }
        }
        return count;
    }

private:
    size_t rows_;              // Number of rows in the grid
    size_t cols_;              // Number of columns in the grid
    std::vector<bool> grid_;   // 1D vector storing the cell states
};

} // namespace gol

#endif