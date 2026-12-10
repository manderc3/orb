#include "orb/container/matrix.hpp"
#include <catch2/catch_test_macros.hpp>

template <typename T> void CheckRow(const Matrix2D<T>& m, const std::size_t rowNum, const std::vector<T> values)
{
  REQUIRE(rowNum < m.GetHeight());
  REQUIRE(values.size() == m.GetWidth());

  for (std::size_t i = 0; i < m.GetWidth(); i++)
  {
    REQUIRE(m[i, rowNum] == values[i]);
  }
}

TEST_CASE("Assign values to a matrix.")
{
  const std::size_t width = 10, height = 20;
  Matrix2D<int> m(width, height);

  REQUIRE_NOTHROW(m.UpdateRow(0, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), "Threw while updating row 0");
  REQUIRE_NOTHROW(m.UpdateRow(1, {10, 11, 12, 13, 14, 15, 16, 17, 18, 19}), "Threw while updating row 1");
  REQUIRE_NOTHROW(m.UpdateRow(2, {20, 21, 22, 23, 24, 25, 26, 27, 28, 29}), "Threw while updating row 2");
  REQUIRE_NOTHROW(m.UpdateRow(3, {30, 31, 32, 33, 34, 35, 36, 37, 38, 39}), "Threw while updating row 3");
  REQUIRE_NOTHROW(m.UpdateRow(4, {40, 41, 42, 43, 44, 45, 46, 47, 48, 49}), "Threw while updating row 4");
  REQUIRE_NOTHROW(m.UpdateRow(5, {50, 51, 52, 53, 54, 55, 56, 57, 58, 59}), "Threw while updating row 5");
  REQUIRE_NOTHROW(m.UpdateRow(6, {60, 61, 62, 63, 64, 65, 66, 67, 68, 69}), "Threw while updating row 6");
  REQUIRE_NOTHROW(m.UpdateRow(7, {70, 71, 72, 73, 74, 75, 76, 77, 78, 79}), "Threw while updating row 7");
  REQUIRE_NOTHROW(m.UpdateRow(8, {80, 81, 82, 83, 84, 85, 86, 87, 88, 89}), "Threw while updating row 8");
  REQUIRE_NOTHROW(m.UpdateRow(9, {90, 91, 92, 93, 94, 95, 96, 97, 98, 99}), "Threw while updating row 9");

  CheckRow(m, 0, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9});
  CheckRow(m, 1, {10, 11, 12, 13, 14, 15, 16, 17, 18, 19});
  CheckRow(m, 2, {20, 21, 22, 23, 24, 25, 26, 27, 28, 29});
  CheckRow(m, 3, {30, 31, 32, 33, 34, 35, 36, 37, 38, 39});
  CheckRow(m, 4, {40, 41, 42, 43, 44, 45, 46, 47, 48, 49});
  CheckRow(m, 5, {50, 51, 52, 53, 54, 55, 56, 57, 58, 59});
  CheckRow(m, 6, {60, 61, 62, 63, 64, 65, 66, 67, 68, 69});
  CheckRow(m, 7, {70, 71, 72, 73, 74, 75, 76, 77, 78, 79});
  CheckRow(m, 8, {80, 81, 82, 83, 84, 85, 86, 87, 88, 89});
  CheckRow(m, 9, {90, 91, 92, 93, 94, 95, 96, 97, 98, 99});
}

TEST_CASE("Grow the matrix by adding columns and rows.")
{
  Matrix2D<int> m;
  REQUIRE_NOTHROW(m.AddColumns(4), "Threw when adding four columns.");
  REQUIRE_NOTHROW(m[0, 0] = 10, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(m[1, 0] = 20, "Threw while setting cell [1, 0].");
  REQUIRE_NOTHROW(m[2, 0] = 30, "Threw while setting cell [2, 0].");
  REQUIRE_NOTHROW(m[3, 0] = 40, "Threw while setting cell [3, 0].");
  CheckRow(m, 0, {10, 20, 30, 40});

  REQUIRE_NOTHROW(m.AddRowBelow(), "Threw while adding bottom row.");
  REQUIRE_NOTHROW(m[0, 0] = 10, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(m[1, 0] = 20, "Threw while setting cell [1, 0].");
  REQUIRE_NOTHROW(m[2, 0] = 30, "Threw while setting cell [2, 0].");
  REQUIRE_NOTHROW(m[3, 0] = 40, "Threw while setting cell [3, 0].");
  REQUIRE_NOTHROW(m[0, 1] = 50, "Threw while setting cell [0, 1].");
  REQUIRE_NOTHROW(m[1, 1] = 60, "Threw while setting cell [1, 1].");
  REQUIRE_NOTHROW(m[2, 1] = 70, "Threw while setting cell [2, 1].");
  REQUIRE_NOTHROW(m[3, 1] = 80, "Threw while setting cell [3, 1].");
  CheckRow(m, 0, {10, 20, 30, 40});
  CheckRow(m, 1, {50, 60, 70, 80});

  REQUIRE_NOTHROW(m.AddRowAbove(), "Threw while adding new top row.");
  REQUIRE_NOTHROW(m[0, 0] = 90, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(m[1, 0] = 100, "Threw while setting cell [1, 0].");
  REQUIRE_NOTHROW(m[2, 0] = 110, "Threw while setting cell [2, 0].");
  REQUIRE_NOTHROW(m[3, 0] = 120, "Threw while setting cell [3, 0].");
  REQUIRE_NOTHROW(m[0, 1] = 10, "Threw while setting cell [0, 1].");
  REQUIRE_NOTHROW(m[1, 1] = 20, "Threw while setting cell [1, 1].");
  REQUIRE_NOTHROW(m[2, 1] = 30, "Threw while setting cell [2, 1].");
  REQUIRE_NOTHROW(m[3, 1] = 40, "Threw while setting cell [3, 1].");
  REQUIRE_NOTHROW(m[0, 2] = 50, "Threw while setting cell [0, 2].");
  REQUIRE_NOTHROW(m[1, 2] = 60, "Threw while setting cell [1, 2].");
  REQUIRE_NOTHROW(m[2, 2] = 70, "Threw while setting cell [2, 2].");
  REQUIRE_NOTHROW(m[3, 2] = 80, "Threw while setting cell [3, 2].");
  CheckRow(m, 0, {90, 100, 110, 120});
  CheckRow(m, 1, {10, 20, 30, 40});
  CheckRow(m, 2, {50, 60, 70, 80});

  REQUIRE_NOTHROW(m.AddColumns(2), "Threw when adding two additional columns.");
  REQUIRE_NOTHROW(m[4, 0] = 130, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(m[5, 0] = 140, "Threw while setting cell [1, 0].");
  REQUIRE_NOTHROW(m[4, 1] = 50, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(m[5, 1] = 60, "Threw while setting cell [1, 0].");
  REQUIRE_NOTHROW(m[4, 2] = 90, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(m[5, 2] = 100, "Threw while setting cell [1, 0].");
  CheckRow(m, 0, {90, 100, 110, 120, 130, 140});
  CheckRow(m, 1, {10, 20, 30, 40, 50, 60});
  CheckRow(m, 2, {50, 60, 70, 80, 90, 100});
}