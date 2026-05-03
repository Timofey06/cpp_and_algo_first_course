#include <iostream>
#include "Calculator.hpp"

int main()
{
  std::cout << Calculator<int>::CalculateExpr("((((5)");
}

