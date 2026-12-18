#include <iostream>
#include <limits>
#include <cstddef>
#include <cstdlib>
#include <cctype>

namespace belova {
  constexpr int ERROR_CODE = 1;
  constexpr std::size_t INITIAL_CAPACITY = 128;

  std::size_t stringLength(const char *string)
  {
    std::size_t length = 0;
    while (string[length] != '\0') {
      ++length;
    }
    return length;
  }

  char *readLine(std::size_t &length)
  {
    std::size_t capacity = INITIAL_CAPACITY;
    char *buffer = static_cast< char * >(std::malloc(capacity));

    if (buffer == nullptr) {
      return nullptr;
    }

    length = 0;
    char character = '\0';

    while (std::cin.get(character) && character != '\n') {
      if (length >= capacity - 1) {
        if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
          std::free(buffer);
          return nullptr;
        }

        const std::size_t new_capacity = capacity * 2;
        char *new_buffer = static_cast< char * >(std::malloc(new_capacity));

        if (new_buffer == nullptr) {
          std::free(buffer);
          return nullptr;
        }

        for (std::size_t i = 0; i <= length; ++i) {
          new_buffer[i] = buffer[i];
        }

        std::free(buffer);
        buffer = new_buffer;
        capacity = new_capacity;
      }

      buffer[length] = character;
      ++length;
    }

    if (std::cin.bad() || (!std::cin.eof() && std::cin.fail())) {
      std::free(buffer);
      return nullptr;
    }

    buffer[length] = '\0';
    return buffer;
  }

  bool containsChar(const char *string, char character)
  {
    for (std::size_t i = 0; string[i] != '\0'; ++i) {
      if (string[i] == character) {
        return true;
      }
    }
    return false;
  }

  std::size_t makeUncommonSymbols(const char *first, const char *second, char *result)
  {
    std::size_t length = 0;
    result[0] = '\0';
    for (std::size_t i = 0; second[i] != '\0'; ++i) {
      if (!containsChar(first, second[i]) && !containsChar(result, second[i])) {
        result[length] = second[i];
        ++length;
        result[length] = '\0';
      }
    }

    for (std::size_t i = 0; first[i] != '\0'; ++i) {
      if (!containsChar(second, first[i]) && !containsChar(result, first[i])) {
        result[length] = first[i];
        ++length;
        result[length] = '\0';
      }
    }

    return length;
  }

  std::size_t removeVowels(const char *source, char *result)
  {
    std::size_t length = 0;

    for (std::size_t i = 0; source[i] != '\0'; ++i) {
      const int character = std::tolower(static_cast< unsigned char >(source[i]));

      if (character != 'a' && character != 'e' && character != 'i' && character != 'o' && character != 'u') {
        result[length] = source[i];
        ++length;
      }
    }

    result[length] = '\0';
    return length;
  }

  int process()
  {
    std::size_t input_length = 0;
    char *input = readLine(input_length);

    if (input == nullptr) {
      std::cerr << "Error: unable to read input or allocate memory\n";
      return ERROR_CODE;
    }

    const char *second_string = "abc_ef";
    const std::size_t second_length = stringLength(second_string);
    const std::size_t max_size = std::numeric_limits< std::size_t >::max();

    if (second_length == max_size || input_length > max_size - second_length - 1) {
      std::cerr << "Error: string size overflow\n";
      std::free(input);
      return ERROR_CODE;
    }

    const std::size_t result_capacity = input_length + second_length + 1;

    char *uncommon_result = static_cast< char * >(std::malloc(result_capacity));

    if (uncommon_result == nullptr) {
      std::cerr << "Error: unable to allocate memory\n";
      std::free(input);
      return ERROR_CODE;
    }

    if (input_length == max_size) {
      std::cerr << "Error: string size overflow\n";
      std::free(uncommon_result);
      std::free(input);
      return ERROR_CODE;
    }

    char *vowels_result = static_cast< char * >(std::malloc(input_length + 1));

    if (vowels_result == nullptr) {
      std::cerr << "Error: unable to allocate memory\n";
      std::free(uncommon_result);
      std::free(input);
      return ERROR_CODE;
    }

    makeUncommonSymbols(input, second_string, uncommon_result);
    removeVowels(input, vowels_result);

    std::cout << uncommon_result << '\n';
    std::cout << vowels_result << '\n';

    std::free(vowels_result);
    std::free(uncommon_result);
    std::free(input);

    return 0;
  }
}

int main()
{
  return belova::process();
}
