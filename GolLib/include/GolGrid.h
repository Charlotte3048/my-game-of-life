#ifndef golGrid_h
#define golGrid_h

#include <vector>
#include <iostream>
#include <stdexcept>
#include <random>

namespace gol {

class Grid {
public:
    // 构造函数：初始化指定大小的网格，所有细胞初始为死（false）
    Grid(size_t rows, size_t cols) : rows_(rows), cols_(cols), grid_(rows * cols, false) {}

    // 新构造函数：随机初始化指定数量的活细胞
    Grid(size_t rows, size_t cols, size_t numAliveCells, unsigned int seed = std::random_device{}())
        : rows_(rows), cols_(cols), grid_(rows * cols, false) {
        if (numAliveCells > rows * cols) {
            throw std::invalid_argument("Number of alive cells cannot exceed total number of cells");
        }

        // 使用 Mersenne Twister 随机数生成器
        std::mt19937 gen(seed);
        std::uniform_int_distribution<size_t> rowDist(0, rows_ - 1);
        std::uniform_int_distribution<size_t> colDist(0, cols_ - 1);

        // 随机设置 numAliveCells 个活细胞
        size_t placed = 0;
        while (placed < numAliveCells) {
            size_t row = rowDist(gen);
            size_t col = colDist(gen);
            if (!getCell(row, col)) {  // 如果该位置还未被置为活
                setCell(row, col, true);
                ++placed;
            }
        }
    }

    // 打印网格到屏幕，活细胞为 'o'，死细胞为 '-'
    void printGrid() const {
        for (size_t row = 0; row < rows_; ++row) {
            for (size_t col = 0; col < cols_; ++col) {
                std::cout << (getCell(row, col) ? 'o' : '-') << ' ';
            }
            std::cout << '\n'; // 每行末尾换行
        }
        std::cout << std::endl; // 最后刷新缓冲区
    }

    // 获取指定细胞状态
    bool getCell(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }
        return grid_[row * cols_ + col];
    }

    // 设置指定细胞状态
    void setCell(size_t row, size_t col, bool state) {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Grid index out of bounds");
        }
        grid_[row * cols_ + col] = state;
    }

    // 计算活细胞总数
    size_t countAliveCells() const {
        size_t count = 0;
        for (bool cell : grid_) {
            if (cell) ++count;
        }
        return count;
    }
    
    // 检查两个网格是否相等
    bool isEqual(const Grid& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            return false;
        }
        return grid_ == other.grid_;
    }

    // 获取行数
    size_t getRows() const { return rows_; }

    // 获取列数
    size_t getCols() const { return cols_; }

private:
    size_t rows_; // 网格行数
    size_t cols_; // 网格列数
    std::vector<bool> grid_; // 网格数据，使用一维向量存储二维网格



};

} // namespace gol

#endif
