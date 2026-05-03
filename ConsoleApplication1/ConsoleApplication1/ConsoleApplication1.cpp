#include <iostream>

int main()
{
	int a;
	int sum = 0;
	for (int i = 0; i < 10; i++)
	{
		std::cin >> a;
		sum += a;
	}
	std::cout << sum;
}
