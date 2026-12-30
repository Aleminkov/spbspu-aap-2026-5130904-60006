#include <cctype>
#include <cstddef>
#include <iostream>
#include <limits>

namespace zorin {
  constexpr unsigned int charCount = std::numeric_limits< unsigned char >::max() + 1u;
  constexpr int alphabetSize = 26;
  constexpr size_t initialCapacity = 32;

  char * missingLetters(const char * src, char * out) noexcept
  {
    bool seen[alphabetSize] = {};
    for (; *src; ++src) {
      const int ch = std::tolower(static_cast< unsigned char >(*src));
      if (ch >= 'a' && ch <= 'z') {
        seen[ch - 'a'] = true;
      }
    }
    char * pos = out;
    for (int i = 0; i < alphabetSize; ++i) {
      if (!seen[i]) {
        *pos++ = static_cast< char >('a' + i);
      }
    }
    *pos = '\0';
    return out;
  }

  char * uncommon(const char * a, const char * b, char * out) noexcept
  {
    bool first[charCount] = {};
    bool second[charCount] = {};
    for (; *a; ++a) {
      first[static_cast< unsigned char >(*a)] = true;
    }
    for (; *b; ++b) {
      second[static_cast< unsigned char >(*b)] = true;
    }
    char * pos = out;
    for (unsigned int i = 1; i < charCount; ++i) {
      if (first[i] != second[i]) {
        *pos++ = static_cast< char >(i);
      }
    }
    *pos = '\0';
    return out;
  }

  char * readLine(std::istream & in)
  {
    size_t capacity = initialCapacity;
    size_t size = 0;
    char * line = new char[capacity];
    try {
      char ch = '\0';
      in >> std::noskipws;
      while (in >> ch && ch != '\n') {
        if (size == capacity - 1) {
          if (capacity > std::numeric_limits< size_t >::max() / 2) {
            delete[] line;
            return nullptr;
          }
          capacity *= 2;
          char * const bigger = new char[capacity];
          for (size_t i = 0; i < size; ++i) {
            bigger[i] = line[i];
          }
          delete[] line;
          line = bigger;
        }
        line[size++] = ch;
      }
    } catch (...) {
      delete[] line;
      throw;
    }
    line[size] = '\0';
    return line;
  }
}

int main()
{
  constexpr int memoryError = 1;
  constexpr int inputError = 2;
  char * line = nullptr;
  char * result = nullptr;
  try {
    line = zorin::readLine(std::cin);
    if (!line) {
      std::cerr << "Cannot allocate memory for the string\n";
      return memoryError;
    }
    if (std::cin.bad() || (std::cin.eof() && !*line)) {
      delete[] line;
      std::cerr << "Cannot read the input string\n";
      return inputError;
    }
    result = new char[zorin::charCount];
  } catch (...) {
    delete[] line;
    std::cerr << "Cannot allocate memory for the string\n";
    return memoryError;
  }
  std::cout << zorin::missingLetters(line, result) << '\n';
  std::cout << zorin::uncommon(line, "abc ef", result) << '\n';
  delete[] result;
  delete[] line;
}
