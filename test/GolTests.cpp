#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include "GolGrid.h"

using namespace Catch::Matchers;
using namespace gol;

TEST_CASE( "A test", "Example test" ) {
  int a = 5;
  REQUIRE( a < 6 );
}

TEST_CASE("Grid instantiation and basic operations", "[Grid]") {
  // 测试实例化
  Grid grid(5, 5);
  REQUIRE(grid.getRows() == 5);
  REQUIRE(grid.getCols() == 5);
  REQUIRE(grid.countAliveCells() == 0); // 初始全为死细胞

  // 测试设置和获取细胞状态
  grid.setCell(1, 1, true);
  grid.setCell(1, 2, true);
  grid.setCell(3, 1, true);
  grid.setCell(3, 2, true);
  REQUIRE(grid.getCell(1, 1) == true);
  REQUIRE(grid.getCell(1, 2) == true);
  REQUIRE(grid.getCell(0, 0) == false);

  // 测试活细胞计数
  REQUIRE(grid.countAliveCells() == 4);

  // 测试网格相等性
  Grid grid2(5, 5);
  grid2.setCell(1, 1, true);
  grid2.setCell(1, 2, true);
  grid2.setCell(3, 1, true);
  grid2.setCell(3, 2, true);
  REQUIRE(grid.isEqual(grid2) == true);

  Grid grid3(5, 5); // 不同网格
  REQUIRE(grid.isEqual(grid3) == false);

  // 测试越界抛出异常
  REQUIRE_THROWS(grid.getCell(5, 0));
  REQUIRE_THROWS(grid.setCell(0, 5, true));
}