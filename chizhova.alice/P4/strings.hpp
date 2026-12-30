#ifndef STRINGS_HPP
#define STRINGS_HPP

#include <cstddef>
#include <iostream>

namespace chizhova
{
  constexpr std::size_t alphabet_size = 'z' - 'a' + 1;

  char * readLine(std::istream & input);
  char * formMissingLetters(const char * source, char * destination) noexcept;
  int hasCommonChars(const char * first, const char * second) noexcept;
}

#endif
