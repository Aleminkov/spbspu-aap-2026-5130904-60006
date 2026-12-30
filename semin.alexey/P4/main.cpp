#include <cctype>
#include <cstddef>
#include <iostream>
#include <limits>
#include <new>

namespace semin {
  constexpr int inputError = 1;
  constexpr int memoryError = 1;

  char* readLine(std::istream& in, std::size_t& length)
  {
    std::size_t capacity = 10;
    length = 0;
    char* text = new char[capacity];
    char character = '\0';

    in >> std::noskipws;
    while (in >> character && character != '\n') {
      if (length == capacity - 1) {
        if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
          delete[] text;
          throw std::bad_alloc();
        }
        const std::size_t new_capacity = capacity * 2;
        char* new_text = nullptr;
        try {
          new_text = new char[new_capacity];
        } catch (const std::bad_alloc&) {
          delete[] text;
          throw;
        }
        for (std::size_t i = 0; i < length; ++i) {
          new_text[i] = text[i];
        }
        delete[] text;
        text = new_text;
        capacity = new_capacity;
      }
      text[length] = character;
      ++length;
    }
    in >> std::skipws;

    if (in.bad() || (in.fail() && (!in.eof() || length == 0))) {
      delete[] text;
      return nullptr;
    }

    text[length] = '\0';
    return text;
  }

  char* replaceSymbol(char* dest, const char* src, char from, char to) noexcept
  {
    std::size_t i = 0;
    while (src[i] != '\0') {
      if (src[i] == from) {
        dest[i] = to;
      } else {
        dest[i] = src[i];
      }
      ++i;
    }
    dest[i] = '\0';
    return dest;
  }

  char* removeVowels(char* dest, const char* src) noexcept
  {
    std::size_t source_index = 0;
    std::size_t target_index = 0;
    while (src[source_index] != '\0') {
      const unsigned char character = static_cast< unsigned char >(src[source_index]);
      const int lowercase = std::tolower(character);
      if (lowercase != 'a' && lowercase != 'e' && lowercase != 'i' && lowercase != 'o' && lowercase != 'u') {
        dest[target_index] = src[source_index];
        ++target_index;
      }
      ++source_index;
    }
    dest[target_index] = '\0';
    return dest;
  }
}

int main()
{
  char* text = nullptr;
  char* result = nullptr;
  try {
    std::size_t length = 0;
    text = semin::readLine(std::cin, length);
    if (!text) {
      std::cerr << "input error\n";
      return semin::inputError;
    }
    result = new char[length + 1];
  } catch (const std::bad_alloc&) {
    delete[] text;
    std::cerr << "memory allocation error\n";
    return semin::memoryError;
  }

  std::cout << semin::replaceSymbol(result, text, 'c', 'b') << '\n';
  std::cout << semin::removeVowels(result, text) << '\n';

  delete[] text;
  delete[] result;
  return 0;
}
