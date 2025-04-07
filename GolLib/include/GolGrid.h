#ifndef golGrid_h
#define golGrid_h

#include <vector>
#include <iostream>
#include <stdexcept>
#include <random>
#include <fstream>
#include <sstream>
#include <string>

namespace gol {

class Grid {
public:
    Grid(size_t rows, size_t cols) : rows_(rows), cols_(cols), grid_(rows * cols, 0) {}

    Grid(size_t rows, size_t cols, size_t numAliveCells, unsigned int seed = std::random_device{}())
        : rows_(rows), cols_(cols), grid_(rows * cols, 0) {
        if (numAliveCells > rows * cols) {
            throw std::invalid_argument("Number of alive cells cannot exceed total number of cells");
        }

        std::mt19937 gen(seed);
        std::uniform_int_distribution<size_t> rowDist(0, rows_ - 1);
        std::uniform_int_distribution<size_t> colDist(0, cols_ - 1);

        size_t placed = 0;
        while (placed < numAliveCells) {
            size_t row = rowDist(gen);
            size_t col = colDist(gen);
            if (!getCell(row, col)) {
                setCell(row, col, true);
                ++placed;
            }
        }
    }

    Grid(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filename);
        }

        std::vector<std::vector<char>> tempGrid;
        std::string line;
        size_t numCols = 0;
        bool firstLine = true;

        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::vector<char> row;
            std::string cell;

            while (iss >> cell) {
                if (cell == "o") {
                    row.push_back(1);
                } else if (cell == "-") {
                    row.push_back(0);
                } else {
                    file.close();
                    throw std::runtime_error("Invalid character in file: " + cell);
                }
            }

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

        rows_ = tempGrid.size();
        cols_ = numCols;
        grid_.resize(rows_ * cols_);

        for (size_t row = 0; row < rows_; ++row) {
            for (size_t col = 0; col < cols_; ++col) {
                setCell(row, col, tempGrid[row][col]);
            }
        }
    }

    void printGrid() const {
        for (size_t row = 0; row < rows_; ++row) {
            for (size_t col = 0; col < cols_; ++col) {
                std::cout << (getCell(row, col) ? 'o' : '-') << ' ';
            }
            std::cout << '\n';
        }
        std::cout << std::endl;
    }

    bool getCell(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }
        return grid_[row * cols_ + col] != 0;
    }

    void setCell(size_t row, size_t col, bool state) {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }
        grid_[row * cols_ + col] = state ? 1 : 0;
    }

    size_t countAliveCells() const {
        size_t count = 0;
        for (char cell : grid_) {
            if (cell) ++count;
        }
        return count;
    }

    bool isEqual(const Grid& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            return false;
        }
        return grid_ == other.grid_;
    }

    size_t getRows() const { return rows_; }

    size_t getCols() const { return cols_; }

    size_t countAliveNeighbours(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }

        size_t count = 0;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) {
                    continue;
                }
                int newRow = static_cast<int>(row) + dr;
                int newCol = static_cast<int>(col) + dc;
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
    size_t rows_;
    size_t cols_;
    std::vector<char> grid_;  // 改为 std::vector<char>
};

} // namespace gol

#endif