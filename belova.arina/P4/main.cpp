#include <iostream>
#include <cstddef>
#include <cstdlib>
#include <limits>

namespace belova {
  constexpr int ERROR_CODE = 1;
  constexpr std::size_t INITIAL_CAPACITY = 16;
  constexpr std::size_t RESULT_EXTRA_CAPACITY = 7;

  char * readLine(std::size_t * length)
  {
    *length = 0;
    std::size_t capacity = INITIAL_CAPACITY;
    char * buffer = static_cast< char * >(std::malloc(capacity));

    if (buffer == nullptr) {
      return nullptr;
    }

    int character = 0;

    while ((character = std::cin.get()) != '\n' && character != EOF) {
      if (*length + 1 >= capacity) {
        if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
          std::free(buffer);
          return nullptr;
        }

        const std::size_t new_capacity = capacity * 2;
        char * const new_buffer = static_cast< char * >(std::malloc(new_capacity));

        if (new_buffer == nullptr) {
          std::free(buffer);
          return nullptr;
        }

        for (std::size_t i = 0; i < *length; ++i) {
          new_buffer[i] = buffer[i];
        }

        std::free(buffer);
        buffer = new_buffer;
        capacity = new_capacity;
      }

      buffer[*length] = static_cast< char >(character);
      ++(*length);
    }

    if (character == EOF && *length == 0) {
      std::free(buffer);
      return nullptr;
    }

    if (std::cin.bad()) {
      std::free(buffer);
      return nullptr;
    }

    buffer[*length] = '\0';
    return buffer;
  }

  int containsChar(const char * str, char character)
  {
    for (std::size_t i = 0; str[i] != '\0'; ++i) {
      if (str[i] == character) {
        return 1;
      }
    }

    return 0;
  }

  void makeUncommonSymbols(const char * first, const char * second, char * result)
  {
    std::size_t length = 0;
    result[0] = '\0';

    for (std::size_t i = 0; first[i] != '\0'; ++i) {
      if (!containsChar(second, first[i]) && !containsChar(result, first[i])) {
        result[length] = first[i];
        ++length;
        result[length] = '\0';
      }
    }

    for (std::size_t i = 0; second[i] != '\0'; ++i) {
      if (!containsChar(first, second[i]) && !containsChar(result, second[i])) {
        result[length] = second[i];
        ++length;
        result[length] = '\0';
      }
    }
  }

  int isVowel(char character)
  {
    return character == 'a' || character == 'e' || character == 'i' || character == 'o' || character == 'u'
        || character == 'A' || character == 'E' || character == 'I' || character == 'O' || character == 'U';
  }

  void removeVowels(const char * input, char * result)
  {
    std::size_t length = 0;

    for (std::size_t i = 0; input[i] != '\0'; ++i) {
      if (!isVowel(input[i])) {
        result[length] = input[i];
        ++length;
      }
    }

    result[length] = '\0';
  }

  int process()
  {
    std::size_t input_length = 0;
    char * const input = readLine(&input_length);

    if (input == nullptr) {
      std::cerr << "Error: failed to read input." << '\n';
      return ERROR_CODE;
    }

    const char * const second_string = "abc_ef";

    if (input_length > std::numeric_limits< std::size_t >::max() - RESULT_EXTRA_CAPACITY) {
      std::cerr << "Error: input is too large." << '\n';
      std::free(input);
      return ERROR_CODE;
    }

    const std::size_t result_capacity = input_length + RESULT_EXTRA_CAPACITY;

    char * const uncommon_result = static_cast< char * >(std::malloc(result_capacity));
    char * const vowels_result = static_cast< char * >(std::malloc(input_length + 1));

    if (uncommon_result == nullptr || vowels_result == nullptr) {
      std::cerr << "Error: memory allocation failed." << '\n';
      std::free(input);
      std::free(uncommon_result);
      std::free(vowels_result);
      return ERROR_CODE;
    }

    makeUncommonSymbols(input, second_string, uncommon_result);
    removeVowels(input, vowels_result);

    std::cout << uncommon_result << '\n';
    std::cout << vowels_result << '\n';

    std::free(input);
    std::free(uncommon_result);
    std::free(vowels_result);

    return 0;
  }
}

int main()
{
  return belova::process();
}
