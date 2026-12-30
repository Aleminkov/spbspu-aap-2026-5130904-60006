#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>

namespace semin
{
  constexpr std::size_t max_fixed_size = 10000;

  bool readDimensions(std::istream& input, std::size_t& rows, std::size_t& cols, bool fixed)
  {
    long long row_count = 0;
    long long column_count = 0;
    if (!(input >> row_count >> column_count) || row_count < 0 || column_count < 0
        || ((row_count == 0) != (column_count == 0)))
    {
      std::cerr << "Неверные размеры матрицы во входном файле\n";
      return false;
    }

    const unsigned long long max_size = static_cast< unsigned long long >(std::numeric_limits< std::size_t >::max());
    if (static_cast< unsigned long long >(row_count) > max_size
        || static_cast< unsigned long long >(column_count) > max_size)
    {
      std::cerr << "Переполнение размеров матрицы\n";
      return false;
    }

    rows = static_cast< std::size_t >(row_count);
    cols = static_cast< std::size_t >(column_count);
    if (rows > 0 && cols > std::numeric_limits< std::size_t >::max() / rows)
    {
      std::cerr << "Переполнение размеров матрицы\n";
      return false;
    }

    const std::size_t total = rows * cols;
    if (fixed && total > max_fixed_size)
    {
      std::cerr << "Размер матрицы превышает лимит для статического массива\n";
      return false;
    }
    if (total > std::numeric_limits< std::size_t >::max() / sizeof(int)
        || cols > std::numeric_limits< std::size_t >::max() / sizeof(int)
        || static_cast< unsigned long long >(total)
            > static_cast< unsigned long long >(std::numeric_limits< long long >::max()))
    {
      std::cerr << "Переполнение размеров матрицы\n";
      return false;
    }
    return true;
  }

  bool readMatrix(std::istream& input, int* matrix, std::size_t total)
  {
    for (std::size_t index = 0; index < total; ++index)
    {
      if (!(input >> matrix[index]))
      {
        return false;
      }
    }
    return true;
  }

  std::size_t countSaddlePoints(const int* matrix, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return 0;
    }

    int maximin = std::numeric_limits< int >::min();
    std::size_t matching_rows = 0;
    for (std::size_t row = 0; row < rows; ++row)
    {
      int minimum = matrix[row * cols];
      for (std::size_t col = 1; col < cols; ++col)
      {
        const int value = matrix[row * cols + col];
        if (value < minimum)
        {
          minimum = value;
        }
      }

      if (minimum > maximin)
      {
        maximin = minimum;
        matching_rows = 1;
      }
      else if (minimum == maximin)
      {
        ++matching_rows;
      }
    }

    std::size_t matching_cols = 0;
    for (std::size_t col = 0; col < cols; ++col)
    {
      std::size_t row = 0;
      while (row < rows && matrix[row * cols + col] <= maximin)
      {
        ++row;
      }
      if (row == rows)
      {
        ++matching_cols;
      }
    }
    return matching_rows * matching_cols;
  }

  void subtractSpiralSteps(int* matrix, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return;
    }
    const std::size_t total = rows * cols;
    std::size_t top = 0;
    std::size_t bottom = rows - 1;
    std::size_t left = 0;
    std::size_t right = cols - 1;
    long long row = 0;
    long long column = 0;
    long long row_direction = 0;
    long long column_direction = 1;

    for (std::size_t index = 0; index < total; ++index)
    {
      const long long step = static_cast< long long >(index) + 1;
      const std::size_t matrix_row = static_cast< std::size_t >(row);
      const std::size_t matrix_column = static_cast< std::size_t >(column);
      const std::size_t matrix_index = matrix_row * cols + matrix_column;
      const long long value = matrix[matrix_index];
      const long long min_value = std::numeric_limits< int >::min();
      if (step > value - min_value)
      {
        throw std::overflow_error("Переполнение при изменении элемента матрицы");
      }
      matrix[matrix_index] = static_cast< int >(value - step);

      if (index + 1 == total)
      {
        break;
      }

      if (column_direction == 1 && static_cast< std::size_t >(column) == right)
      {
        ++top;
        row_direction = 1;
        column_direction = 0;
      }
      else if (row_direction == 1 && static_cast< std::size_t >(row) == bottom)
      {
        --right;
        row_direction = 0;
        column_direction = -1;
      }
      else if (column_direction == -1 && static_cast< std::size_t >(column) == left)
      {
        --bottom;
        row_direction = -1;
        column_direction = 0;
      }
      else if (row_direction == -1 && static_cast< std::size_t >(row) == top)
      {
        ++left;
        row_direction = 0;
        column_direction = 1;
      }

      row += row_direction;
      column += column_direction;
    }
  }

  bool writeMatrix(const char* path, const int* matrix, std::size_t rows, std::size_t cols, std::size_t count)
  {
    std::ofstream output(path);
    if (!output.is_open())
    {
      std::cerr << "Не удалось открыть выходной файл для записи\n";
      return false;
    }

    const std::size_t total = rows * cols;
    output << count << "\n";
    output << rows << " " << cols;
    for (std::size_t index = 0; index < total; ++index)
    {
      output << " " << matrix[index];
    }
    output << "\n";

    const bool output_is_good = output.good();
    output.close();

    if (!output_is_good)
    {
      std::cerr << "Ошибка записи в выходной файл\n";
      return false;
    }
    return true;
  }

  bool processMatrix(std::ifstream& input, const char* path, int* matrix, std::size_t rows, std::size_t cols)
  {
    if (!readMatrix(input, matrix, rows * cols))
    {
      std::cerr << "Не удалось прочитать элементы матрицы\n";
      return false;
    }
    input.close();

    const std::size_t count = countSaddlePoints(matrix, rows, cols);
    try
    {
      subtractSpiralSteps(matrix, rows, cols);
    }
    catch (const std::overflow_error& error)
    {
      std::cerr << error.what() << "\n";
      return false;
    }
    return writeMatrix(path, matrix, rows, cols, count);
  }
}

int main(int argc, char** argv)
{
  const int err_args = 1;
  const int err_data = 2;

  constexpr int expected_argc = 4;
  constexpr char fixed_mode = '1';
  constexpr char dynamic_mode = '2';

  if (argc != expected_argc)
  {
    std::cerr << "Неверное количество аргументов командной строки\n";
    return err_args;
  }

  const char mode = argv[1][0];
  if ((mode != fixed_mode && mode != dynamic_mode) || argv[1][1] != '\0')
  {
    std::cerr << "Неверный первый параметр командной строки\n";
    return err_args;
  }

  std::ifstream input(argv[2]);
  if (!input.is_open())
  {
    std::cerr << "Не удалось открыть входной файл\n";
    return err_data;
  }

  std::size_t rows = 0;
  std::size_t cols = 0;
  if (!semin::readDimensions(input, rows, cols, mode == fixed_mode))
  {
    return err_data;
  }

  if (mode == fixed_mode)
  {
    int matrix[semin::max_fixed_size];
    return semin::processMatrix(input, argv[3], matrix, rows, cols) ? 0 : err_data;
  }

  int* matrix = nullptr;
  try
  {
    matrix = new int[rows * cols];
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Ошибка выделения динамической памяти\n";
    return err_data;
  }

  const bool success = semin::processMatrix(input, argv[3], matrix, rows, cols);
  delete[] matrix;
  return success ? 0 : err_data;
}
