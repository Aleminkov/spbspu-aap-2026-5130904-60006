#include <iostream>
#include <limits>

namespace sergeev
{
  class SequenceCounter
  {
  public:
    void addNumber(int number) noexcept;
    bool printResults(std::ostream &out, std::ostream &err) const;

  private:
    int previous_ = 0;
    bool was_decreasing_ = false;
    int triple_count_ = 0;
    bool triple_overflow_ = false;
    int minimum_ = 0;
    int minimum_count_ = 0;
    bool minimum_overflow_ = false;

    void updateTriples(int number) noexcept;
    void updateMinimum(int number) noexcept;
  };

  int process(std::istream &in, std::ostream &out, std::ostream &err);
}

void sergeev::SequenceCounter::addNumber(int number) noexcept
{
  if (minimum_count_ == 0)
  {
    previous_ = number;
    minimum_ = number;
  }
  updateTriples(number);
  updateMinimum(number);
}

void sergeev::SequenceCounter::updateTriples(int number) noexcept
{
  const bool decreasing = number < previous_;
  if (was_decreasing_ && decreasing)
  {
    if (triple_count_ == std::numeric_limits< int >::max())
    {
      triple_overflow_ = true;
    }
    else
    {
      ++triple_count_;
    }
  }
  was_decreasing_ = decreasing;
  previous_ = number;
}

void sergeev::SequenceCounter::updateMinimum(int number) noexcept
{
  if (number < minimum_)
  {
    minimum_ = number;
    minimum_count_ = 0;
    minimum_overflow_ = false;
  }
  if (number == minimum_)
  {
    if (minimum_count_ == std::numeric_limits< int >::max())
    {
      minimum_overflow_ = true;
    }
    else
    {
      ++minimum_count_;
    }
  }
}

bool sergeev::SequenceCounter::printResults(std::ostream &out, std::ostream &err) const
{
  if (triple_overflow_)
  {
    err << "error calculation 10\n";
  }
  else
  {
    out << triple_count_ << '\n';
  }

  if (minimum_overflow_)
  {
    err << "error calculation 16\n";
  }
  else
  {
    out << minimum_count_ << '\n';
  }
  return !triple_overflow_ && !minimum_overflow_;
}

int sergeev::process(std::istream &in, std::ostream &out, std::ostream &err)
{
  SequenceCounter counter;
  int number = 0;
  while ((in >> number) && (number != 0))
  {
    counter.addNumber(number);
  }
  if (!in)
  {
    const int invalid_input = 1;
    err << "error import\n";
    return invalid_input;
  }
  const int calculation_error = 2;
  return counter.printResults(out, err) ? 0 : calculation_error;
}

int main()
{
  return sergeev::process(std::cin, std::cout, std::cerr);
}
