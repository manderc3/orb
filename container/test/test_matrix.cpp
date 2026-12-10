#include "orb/container/matrix.hpp"
#include <catch2/catch_test_macros.hpp>

template <typename T> void CheckRow(const Matrix2D<T>& m, const std::size_t rowNum, const std::vector<T> values)
{
  REQUIRE(rowNum < m.GetHeight());
  REQUIRE(values.size() == m.GetWidth());

  for (std::size_t i = 0; i < rowNum; i++)
  {
    REQUIRE(m[i, rowNum] == values[i]);
  }
}

// TODO
// When new columns or rows are added. Use values other than
// zero so we can see unique values are at correct positions
// after additional rows or columns are added.
TEST_CASE("Adding columns and rows.")
{
  Matrix2D<int> m;
  REQUIRE_NOTHROW(m.AddColumns(4), "Threw when adding four columns.");
  REQUIRE_NOTHROW(m[0, 0] = 10, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(m[1, 0] = 20, "Threw while setting cell [1, 0].");
  REQUIRE_NOTHROW(m[2, 0] = 30, "Threw while setting cell [2, 0].");
  REQUIRE_NOTHROW(m[3, 0] = 40, "Threw while setting cell [3, 0].");
  CheckRow(m, 0, {10, 20, 30, 40});

  REQUIRE_NOTHROW(m.AddRowBelow(), "Threw while adding bottom row.");
  CheckRow(m, 0, {10, 20, 30, 40});
  CheckRow(m, 1, {0, 0, 0, 0});

  REQUIRE_NOTHROW(m.AddRowAbove(), "Threw while adding new top row.");
  CheckRow(m, 0, {0, 0, 0, 0});
  CheckRow(m, 1, {10, 20, 30, 40});
  CheckRow(m, 2, {0, 0, 0, 0});

  REQUIRE_NOTHROW(m.AddColumns(2), "Threw when adding two additional columns.");
  CheckRow(m, 0, {0, 0, 0, 0, 0, 0});
  CheckRow(m, 1, {10, 20, 30, 40, 0, 0});
  CheckRow(m, 2, {0, 0, 0, 0, 0, 0});
}