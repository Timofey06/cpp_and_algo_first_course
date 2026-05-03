#include <iostream>
#include <vector>


int main()
{
    const std::vector<int8_t> vec{ '0', '1', '2', '3', '4' };
	for (size_t i = 0; i < vec.size(); i++)
	{
		if (vec[i] == 0)
		{
			std::cout << "aaaa";
		}
	}
}
