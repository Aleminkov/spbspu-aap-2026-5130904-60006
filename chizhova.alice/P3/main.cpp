#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>

namespace chizhova
{
  static bool readDimension(std::istream &input, std::size_t &dimension)
  {
    input >> std::ws;
    if (input.peek() == '-')
    {
      return false;
    }
    return static_cast< bool >(input >> dimension);
  }

  static std::size_t countColumns(const int *matrix, std::size_t rows, std::size_t cols)
  {
    if (rows == 0)
    {
      return 0;
    }
    std::size_t count = 0;
    for (std::size_t col = 0; col < cols; ++col)
    {
      bool has_equal = false;
      for (std::size_t row = 1; row < rows; ++row)
      {
        if (matrix[row * cols + col] == matrix[(row - 1) * cols + col])
        {
          has_equal = true;
          break;
        }
      }
      if (!has_equal)
      {
        ++count;
      }
    }
    return count;
  }

  static long long sumDiagonal(const int *matrix, std::size_t rows, std::size_t cols, std::size_t row, std::size_t col)
  {
    long long sum = 0;
    while (row < rows && col < cols)
    {
      sum += matrix[row * cols + col];
      ++row;
      ++col;
    }
    return sum;
  }

  static long long findMinDiagonalSum(const int *matrix, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0 || (rows == 1 && cols == 1))
    {
      return 0;
    }
    long long min_sum = std::numeric_limits< long long >::max();
    for (std::size_t col = 1; col < cols; ++col)
    {
      const long long sum = sumDiagonal(matrix, rows, cols, 0, col);
      if (sum < min_sum)
      {
        min_sum = sum;
      }
    }
    for (std::size_t row = 1; row < rows; ++row)
    {
      const long long sum = sumDiagonal(matrix, rows, cols, row, 0);
      if (sum < min_sum)
      {
        min_sum = sum;
      }
    }
    return min_sum;
  }

  static bool processMatrix(std::istream &input, std::ostream &output, int *matrix, std::size_t rows, std::size_t cols)
  {
    const std::size_t size = rows * cols;
    for (std::size_t index = 0; index < size; ++index)
    {
      if (!(input >> matrix[index]))
      {
        return false;
      }
    }
    output << countColumns(matrix, rows, cols) << '\n';
    output << findMinDiagonalSum(matrix, rows, cols) << '\n';
    output.flush();
    return output.good();
  }

  static int run(int argc, char **argv)
  {
    constexpr int argument_error = 1;
    constexpr int data_error = 2;
    constexpr int expected_argc = 4;
    constexpr char fixed_mode = '1';
    constexpr char dynamic_mode = '2';
    constexpr std::size_t stack_capacity = 10000;
    if (argc != expected_argc || (argv[1][0] != fixed_mode && argv[1][0] != dynamic_mode) || argv[1][1] != '\0')
    {
      std::cerr << "Invalid arguments\n";
      return argument_error;
    }
    std::ifstream input(argv[2]);
    std::ofstream output(argv[3]);
    if (!input || !output)
    {
      std::cerr << "File error\n";
      return argument_error;
    }
    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!readDimension(input, rows) || !readDimension(input, cols))
    {
      std::cerr << "Invalid matrix dimensions\n";
      return data_error;
    }
    const std::size_t max_size = std::numeric_limits< std::size_t >::max() / sizeof(int);
    if (cols != 0 && rows > max_size / cols)
    {
      std::cerr << "Matrix is too large\n";
      return data_error;
    }
    const std::size_t size = rows * cols;
    bool success = false;
    if (argv[1][0] == fixed_mode)
    {
      if (size > stack_capacity)
      {
        std::cerr << "Matrix is too large for fixed storage\n";
        return data_error;
      }
      int matrix[stack_capacity] = {};
      success = processMatrix(input, output, matrix, rows, cols);
    }
    else
    {
      int *const matrix = new (std::nothrow) int[size];
      if (matrix == nullptr)
      {
        std::cerr << "Memory allocation error\n";
        return data_error;
      }
      success = processMatrix(input, output, matrix, rows, cols);
      delete[] matrix;
    }
    if (!success)
    {
      std::cerr << "Matrix input or output error\n";
      return data_error;
    }
    return 0;
  }
}

int main(int argc, char **argv)
{
  return chizhova::run(argc, argv);
}
