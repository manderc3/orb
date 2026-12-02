#ifndef _ORB_MATRIX_HPP_
#define _ORB_MATRIX_HPP_

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T> class Matrix2D
{
public:
  Matrix2D() = default;

  Matrix2D(const std::size_t width, const std::size_t height) : m_Width(width), m_Height(height)
  {
    m_Cells.resize(m_Width * m_Height);
  }

  Matrix2D(const Matrix2D&) = default;
  Matrix2D(Matrix2D&&) = default;

  Matrix2D& operator=(const Matrix2D& rhs)
  {
    m_Width = rhs.m_Width;
    m_Height = rhs.m_Height;
    m_Cells = rhs.m_Cells;
    return *this;
  }

  Matrix2D& operator=(Matrix2D&& rhs)
  {
    m_Width = rhs.m_Width;
    m_Height = rhs.m_Height;
    m_Cells = std::move(rhs.m_Cells);
    return *this;
  }

  T& operator[](const std::size_t x, const std::size_t y)
  {
    std::size_t offset = m_Width * y + x;
    if (offset >= m_Cells.size())
    {
      throw std::runtime_error("Out of bounds access attempt of Matrix2D.");
    }

    return m_Cells[offset];
  }

  const T& operator[](const std::size_t x, const std::size_t y) const
  {
    std::size_t offset = m_Width * y + x;
    if (offset >= m_Cells.size())
    {
      throw std::runtime_error("Out of bounds access attempt of Matrix2D.");
    }

    return m_Cells[offset];
  }

public:
  std::size_t GetWidth() const
  {
    return m_Width;
  }

  std::size_t GetHeight() const
  {
    return m_Height;
  }

  void AddRowAbove()
  {
    for (std::size_t i = 0; i < m_Width; i++)
    {
      m_Cells.insert(m_Cells.begin(), 0);
    }
    m_Height++;
  }

  void AddRowBelow()
  {
    for (std::size_t i = 0; i < m_Width; i++)
    {
      m_Cells.push_back(0);
    }
    m_Height++;
  }

  void AddColumns(const std::size_t newColumnCount)
  {
    if (m_Height == 0)
    {
      for (std::size_t i = 0; i < newColumnCount; i++)
      {
        m_Cells.push_back({});
      }

      m_Height = 1;
      m_Width = newColumnCount;
      return;
    }

    for (std::size_t rowNum = 0; rowNum < newColumnCount; rowNum++)
    {
      for (std::size_t newColNum = 0; newColNum < newColumnCount; newColNum++)
      {
        // Obtain fresh iterators per iteration of the nested loop.
        // Iterators may otherwise be invalidated due to std::vector
        // resizing.
        auto itBegin = m_Cells.begin();

        // Get an iterator to the end of the next row that has not had
        // "newColumnCount" worth of cells added to it.
        auto itNextRowEnd = std::next(itBegin, ((m_Width + newColumnCount) * rowNum) + m_Width);
        m_Cells.insert(itNextRowEnd, {});
      }
    }

    m_Width += newColumnCount;
  }

private:
  std::size_t m_Width = 0;
  std::size_t m_Height = 0;
  std::vector<T> m_Cells;
};

#endif