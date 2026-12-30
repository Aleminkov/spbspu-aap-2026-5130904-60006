#include "strings.hpp"
#include <cctype>
#include <limits>
#include <stdexcept>

char * chizhova::readLine(std::istream & input)
{
  const std::size_t initial_capacity = 16;
  std::size_t capacity = initial_capacity;
  char * buffer = new char[capacity];
  std::size_t length = 0;
  char symbol = '\0';
  try
  {
    while (input.get(symbol) && (symbol != '\n'))
    {
      if (symbol == '\0')
      {
        throw std::runtime_error("Invalid string character");
      }
      if (length + 1 == capacity)
      {
        if (capacity > std::numeric_limits< std::size_t >::max() / 2)
        {
          throw std::length_error("Input string is too long");
        }
        const std::size_t new_capacity = capacity * 2;
        char * const extended = new char[new_capacity];
        for (std::size_t i = 0; i < length; ++i)
        {
          extended[i] = buffer[i];
        }
        delete[] buffer;
        buffer = extended;
        capacity = new_capacity;
      }
      buffer[length++] = symbol;
    }
    if (input.bad() || (input.fail() && (!input.eof() || (length == 0))))
    {
      throw std::runtime_error("Input error");
    }
  }
  catch (...)
  {
    delete[] buffer;
    throw;
  }
  buffer[length] = '\0';
  return buffer;
}

char * chizhova::formMissingLetters(const char * source, char * destination) noexcept
{
  bool present[alphabet_size] = {};
  for (std::size_t i = 0; source[i] != '\0'; ++i)
  {
    const int lower = std::tolower(static_cast< unsigned char >(source[i]));
    if ((lower >= 'a') && (lower <= 'z'))
    {
      present[lower - 'a'] = true;
    }
  }
  std::size_t index = 0;
  for (std::size_t i = 0; i < alphabet_size; ++i)
  {
    if (!present[i])
    {
      destination[index++] = static_cast< char >('a' + i);
    }
  }
  destination[index] = '\0';
  return destination;
}

int chizhova::hasCommonChars(const char * first, const char * second) noexcept
{
  for (std::size_t i = 0; first[i] != '\0'; ++i)
  {
    for (std::size_t j = 0; second[j] != '\0'; ++j)
    {
      if (first[i] == second[j])
      {
        return 1;
      }
    }
  }
  return 0;
}
