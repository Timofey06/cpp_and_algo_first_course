#include <iostream>

//Функция для подсчёта произведения ненулевых цифр натурального числа
uint64_t MultOfNums(uint64_t number) {
	uint64_t mult = 1;
	int temp;
	while (number > 0)
	{
		temp = number % 10;
		if (temp != 0)
		{
			mult *= temp;
		}
		number /= 10;
	}
	return mult;
}

int main() {
	uint64_t number;
	std::cin >> number;
	// Чтобы выйти из цикла можно ввести ноль вместо натурального числа
	while (number != 0)
	{
		std::cout << MultOfNums(number) << std::endl;
		std::cin >> number;
	}
}
