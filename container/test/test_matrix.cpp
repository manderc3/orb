#include "orb/container/matrix.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Adding columns and rows.")
{
  Matrix2D<int> foo;
  REQUIRE_NOTHROW(foo.AddColumns(4), "Threw when adding four columns.");
  REQUIRE_NOTHROW(foo[0, 0] = 10, "Threw while setting cell [0, 0].");
  REQUIRE_NOTHROW(foo[1, 0] = 20, "Threw while setting cell [1, 0].");
  REQUIRE_NOTHROW(foo[2, 0] = 30, "Threw while setting cell [2, 0].");
  REQUIRE_NOTHROW(foo[3, 0] = 40, "Threw while setting cell [3, 0].");

  REQUIRE_NOTHROW(foo.AddRowBelow(), "Threw while adding bottom row.");
  REQUIRE(foo[0, 0] == 10);
  REQUIRE(foo[1, 0] == 20);
  REQUIRE(foo[2, 0] == 30);
  REQUIRE(foo[3, 0] == 40);
  REQUIRE(foo[0, 1] == 0);
  REQUIRE(foo[1, 1] == 0);
  REQUIRE(foo[2, 1] == 0);
  REQUIRE(foo[3, 1] == 0);

  // PrintMatrix(foo);

  // std::cout << "Adding a row above..." << std::endl;
  // foo.AddRowAbove();

  // PrintMatrix(foo);
}