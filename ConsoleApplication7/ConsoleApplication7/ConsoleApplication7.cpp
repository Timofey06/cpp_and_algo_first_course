#include <cmath>
#include <iostream>

double kMagikFuckingConstant = 0.5;

bool IsSimple(int number) {
	for (int i = 2; i < pow(number, kMagikFuckingConstant) + 1; ++i)
	{
		if (number % i == 0)
		{
			return false;
		}
	}
	return true;
}

int FirstSimple(int number) {
	for (int i = 2; i < pow(number, kMagikFuckingConstant) + 1; ++i)
	{
		if (number % i == 0)
		{
			return i;
		}
	}
	return 0;
}

int main() {
    int magic_number;
	std::cin >> magic_number;
	int magic_sum = 0;
	for (int i = 4; i < magic_number+1; i++)
	{
		if (!IsSimple(i))
		{
			magic_sum += FirstSimple(i);
		}
	}
	std::cout << magic_sum;

}

