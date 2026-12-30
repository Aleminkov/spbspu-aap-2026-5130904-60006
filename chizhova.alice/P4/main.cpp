#include <exception>
#include <iostream>
#include "strings.hpp"

int main()
{
  const char * source = nullptr;
  char * result = nullptr;
  try
  {
    source = chizhova::readLine(std::cin);
    result = new char[chizhova::alphabet_size + 1];
    std::cout << chizhova::formMissingLetters(source, result) << '\n';
    std::cout << chizhova::hasCommonChars(source, "abs") << '\n';
  }
  catch (const std::exception & error)
  {
    delete[] source;
    delete[] result;
    std::cerr << error.what() << '\n';
    return 1;
  }
  delete[] source;
  delete[] result;
  if (!std::cout)
  {
    std::cerr << "Output error\n";
    return 2;
  }
  return 0;
}
