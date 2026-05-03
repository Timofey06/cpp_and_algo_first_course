#include <iostream>
#include <vector>

void Foo(std::vector<int>& arr) {
	int first = 0;
	int second = 0;
	while (second != arr.size() - 1 || arr[second] != 0)
	{
		if (first < arr.size() - 1 && arr[first] != 0)
		{
			first++;
		}

		if (second < arr.size() - 1 && arr[second] == 0)
		{
			second++;
		}

		if (arr[first] == 0 && arr[second] != 0)
		{
			std::swap(arr[first], arr[second]);
		}
		std::cout << first << " " << second << std::endl;
	}
}



int main() {
	std::vector<int> arr = { 1, 0, 2, 3, 0, 0, 4 };

	Foo(arr);

	for (int i : arr)
	{
		std::cout << i << " ";
	}


}
