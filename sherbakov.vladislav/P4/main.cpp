#include <cctype>
#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace sherbakov {
  const std::size_t alphabet_size = 26;
  const std::size_t digits_count = 10;
  char * readLine(std::istream & in, std::size_t & out_len);
  std::size_t difLat(const char * str);
  int repDgt(const char * str);
}

char * sherbakov::readLine(std::istream & in, std::size_t & out_len)
{
  const std::size_t init_cap = 32;
  const std::size_t growth = 2;
  const std::size_t max_cap = std::numeric_limits< std::size_t >::max();

  std::size_t cap = init_cap;
  char * buf = new char[cap];
  std::size_t len = 0;

  const std::ios_base::fmtflags saved_flags = in.flags();
  in >> std::noskipws;

  char ch = '\0';
  while ((in >> ch) && (ch != '\n')) {
    if (len + 1 >= cap) {
      if (cap == max_cap) {
        in.flags(saved_flags);
        delete[] buf;
        throw std::length_error("Maximum string size exceeded");
      }

      std::size_t new_cap = 0;
      if (cap > (max_cap / growth)) {
        new_cap = max_cap;
      } else {
        new_cap = cap * growth;
      }

      char * new_buf = nullptr;
      try {
        new_buf = new char[new_cap];
      } catch (...) {
        in.flags(saved_flags);
        delete[] buf;
        throw;
      }

      for (std::size_t i = 0; i < len; ++i) {
        new_buf[i] = buf[i];
      }
      delete[] buf;
      buf = new_buf;
      cap = new_cap;
    }

    buf[len] = ch;
    ++len;
  }

  in.flags(saved_flags);

  if ((len == 0) && (!in)) {
    delete[] buf;
    return nullptr;
  }

  buf[len] = '\0';
  out_len = len;
  return buf;
}

std::size_t sherbakov::difLat(const char * str)
{
  if (str == nullptr) {
    throw std::invalid_argument("Null pointer passed to difLat");
  }

  bool seen[alphabet_size] = {false};
  std::size_t count = 0;

  for (std::size_t i = 0; str[i] != '\0'; ++i) {
    const unsigned char c = static_cast< unsigned char >(str[i]);

    std::size_t idx = alphabet_size;
    if ((c >= 'a') && (c <= 'z')) {
      idx = static_cast< std::size_t >(c - 'a');
    } else if ((c >= 'A') && (c <= 'Z')) {
      idx = static_cast< std::size_t >(c - 'A');
    }

    if ((idx < alphabet_size) && (seen[idx] == false)) {
      seen[idx] = true;
      ++count;
    }
  }

  return count;
}

int sherbakov::repDgt(const char * str)
{
  if (str == nullptr) {
    throw std::invalid_argument("Null pointer passed to repDgt");
  }

  bool seen[digits_count] = {false};
  int repeats = 0;

  for (std::size_t i = 0; str[i] != '\0'; ++i) {
    const unsigned char c = static_cast< unsigned char >(str[i]);
    if (std::isdigit(c) != 0) {
      const std::size_t idx = static_cast< std::size_t >(c - '0');
      if (seen[idx]) {
        ++repeats;
      } else {
        seen[idx] = true;
      }
    }
  }

  if (repeats > 0) {
    return 1;
  }
  return 0;
}

int main()
{
  const int err_code = 1;

  std::size_t len = 0;
  char * line = nullptr;

  try {
    line = sherbakov::readLine(std::cin, len);
  } catch (const std::exception & e) {
    std::cerr << "Memory allocation error while reading string: " << e.what() << "\n";
    return err_code;
  }

  if (line == nullptr) {
    std::cerr << "Stream read error or end of file\n";
    return err_code;
  }

  std::size_t distinct = 0;
  int repeats = 0;

  try {
    distinct = sherbakov::difLat(line);
    repeats = sherbakov::repDgt(line);
  } catch (const std::exception & e) {
    delete[] line;
    std::cerr << "Computation error: " << e.what() << "\n";
    return err_code;
  }

  std::cout << distinct << "\n";
  std::cout << repeats << "\n";

  delete[] line;
  return 0;
}
