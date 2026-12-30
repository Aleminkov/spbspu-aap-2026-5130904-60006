#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>

namespace repina {
  constexpr int exitBadArguments = 1;
  constexpr int exitError = 2;
  constexpr int requiredArgCount = 4;
  constexpr int modeStatic = 1;
  constexpr int modeDynamic = 2;
  constexpr int numberDigits = 1;
  constexpr std::size_t maxElements = 10000;

  bool parseInt(const char* s, int& result)
  {
    result = 0;
    if (s[0] == '1' && s[1] == '\0') {
      result = repina::modeStatic;
      return true;
    }
    if (s[0] == '2' && s[1] == '\0') {
      result = repina::modeDynamic;
      return true;
    }
    return false;
  }

  bool checkRowsAndCols(int rows, int cols, std::size_t limit)
  {
    if (rows < 0 || cols < 0) {
      std::cerr << "wrong with rows and cols" << "\n";
      return false;
    }
    const std::size_t r = static_cast< std::size_t >(rows);
    const std::size_t c = static_cast< std::size_t >(cols);
    if (r != 0 && c > limit / r) {
      std::cerr << "matrix too large" << "\n";
      return false;
    }
    return true;
  }

  bool readElements(std::istream& input, int* data, std::size_t total)
  {
    for (std::size_t i = 0; i < total; i++) {
      if (!(input >> data[i])) {
        std::cerr << "wrong input element" << "\n";
        return false;
      }
    }
    input >> std::ws;
    if (!input.eof()) {
      std::cerr << "too much in the data\n";
      return false;
    }
    return true;
  }

  void buildSmoothedMatrix(const int* data, double* res, std::size_t rows, std::size_t cols)
  {
    for (std::size_t i = 0; i < rows; i++) {
      for (std::size_t j = 0; j < cols; j++) {
        const std::size_t ni_start = i == 0 ? 0 : i - 1;
        const std::size_t ni_end = i == rows - 1 ? rows - 1 : i + 1;
        const std::size_t nj_start = j == 0 ? 0 : j - 1;
        const std::size_t nj_end = j == cols - 1 ? cols - 1 : j + 1;
        long long sum = 0;
        std::size_t count = 0;
        for (std::size_t ni = ni_start; ni <= ni_end; ni++) {
          for (std::size_t nj = nj_start; nj <= nj_end; nj++) {
            if (ni == i && nj == j) {
              continue;
            }
            sum += data[ni * cols + nj];
            count++;
          }
        }
        if (count != 0) {
          res[i * cols + j] = static_cast< double >(sum) / count;
        } else {
          res[i * cols + j] = 0;
        }
      }
    }
  }

  long long findMaxDiagonalSum(const int* data, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 || cols == 0) {
      return 0;
    }
    long long best = 0;
    bool found = false;
    for (std::size_t k = 1; k < rows + cols - 1; k++) {
      const std::size_t startRow = k < rows ? k : 0;
      const std::size_t startCol = k < rows ? 0 : k - rows + 1;

      long long sum = 0;
      for (std::size_t i = startRow, j = startCol; i < rows && j < cols; i++, j++) {
        sum += data[i * cols + j];
      }
      if (!found || sum > best) {
        best = sum;
        found = true;
      }
    }
    return found ? best : 0;
  }
}

int main(int argc, char** argv)
{
  if (argc != repina::requiredArgCount) {
    std::cerr << "wrong number of arguments" << "\n";
    return repina::exitBadArguments;
  }
  const char* const mode = argv[1];
  const char* const input_path = argv[2];
  const char* const output_path = argv[3];
  int mode_num = 0;
  if (!repina::parseInt(mode, mode_num)) {
    std::cerr << "mode error" << "\n";
    return repina::exitBadArguments;
  }

  std::ifstream input(input_path);
  if (!input) {
    std::cerr << "cannot open input file" << "\n";
    return repina::exitError;
  }
  std::ofstream output(output_path);
  if (!output) {
    std::cerr << "cannot open output file" << "\n";
    return repina::exitError;
  }
  int rows = 0;
  int cols = 0;
  if (!(input >> rows >> cols)) {
    std::cerr << "cannot read rows and cols" << "\n";
    return repina::exitError;
  }
  if (!repina::checkRowsAndCols(rows, cols, repina::maxElements)) {
    return repina::exitError;
  }
  const std::size_t rowCount = static_cast< std::size_t >(rows);
  const std::size_t colCount = static_cast< std::size_t >(cols);
  const std::size_t total = rowCount * colCount;
  if (mode_num == repina::modeStatic) {
    int data[repina::maxElements] = {};
    double res[repina::maxElements] = {};
    if (!repina::readElements(input, data, total)) {
      return repina::exitError;
    }
    repina::buildSmoothedMatrix(data, res, rowCount, colCount);
    output << rows << " " << cols << "\n";
    output << std::fixed << std::setprecision(repina::numberDigits);
    for (std::size_t i = 0; i < total; i++) {
      output << res[i] << " ";
    }
    output << "\n";
    output << repina::findMaxDiagonalSum(data, rowCount, colCount) << "\n";
  }

  if (mode_num == repina::modeDynamic) {
    int* const data = new int[total];
    double* const res = new double[total];
    if (!repina::readElements(input, data, total)) {
      delete[] data;
      delete[] res;
      return repina::exitError;
    }
    repina::buildSmoothedMatrix(data, res, rowCount, colCount);
    output << rows << " " << cols << "\n";
    output << std::fixed << std::setprecision(repina::numberDigits);
    for (std::size_t i = 0; i < total; i++) {
      output << res[i] << " ";
    }
    output << "\n";
    output << repina::findMaxDiagonalSum(data, rowCount, colCount) << "\n";
    delete[] data;
    delete[] res;
  }
  return 0;
}
