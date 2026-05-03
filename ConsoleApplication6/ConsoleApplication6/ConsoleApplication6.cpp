#include <iostream>
#include <cmath>

void FoundAllSimple(int number) {
  const double kMagicNumber = 0.5;
  for (int i = 2; i < pow(number, kMagicNumber) + 1; ++i) {
    if (number%i==0) {
  	  std::cout << i << " ";
      number /= i;
  	  --i;
  	}
  }
  if (number > 1) {
    std::cout << number;
  }
  std::cout << std::endl;
}

int main()
{
  int count_of_numbers;
  std::cin >> count_of_numbers;
  int temp;
  for (int i = 0; i < count_of_numbers; ++i) {
    std::cin >> temp;
    FoundAllSimple(temp);
  }
}