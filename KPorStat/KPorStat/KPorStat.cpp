#include <iostream>

int PivotArrayShuffle(int* arr, const int& left, const int& right, const int& pivot) {
	std::swap(arr[pivot], arr[right]);
	bool flag = true;
	int iii = (left - 1);

	for (int j = left; j <= right - 1; j++) {

		if (arr[j] < arr[right]) {
			iii++;
			std::swap(arr[iii], arr[j]);

		}
		else if (arr[j] == arr[right] && flag)
		{
			iii++;
			std::swap(arr[iii], arr[j]);
			flag = false;
		}
		else if (arr[j] == arr[right] && !flag)
		{
			flag = true;
		}
	}
	std::swap(arr[iii + 1], arr[right]);
	return iii + 1;
	
}

int FindPivot(const int& start, const int& end) {
	int tmp = std::rand();
	if (end - start > 1)
	{
		tmp %= (end - start);
	}
	else {
		tmp = 0;
	}

	return start + tmp;
}

void QuickSort(int* arr, int left, int right) {
	if (left >= right)
	{
		return;
	}
	int pivot = FindPivot(left, right);
	int i = PivotArrayShuffle(arr, left, right, pivot);
	QuickSort(arr, left, i - 1);
	QuickSort(arr, i + 1, right);
}

int main()
{
    int num_of_elem;
    std::cin >> num_of_elem;
    int* arr = new int[num_of_elem] {0};
	for (int i = 0; i < num_of_elem; i++)
	{
		std::cin >> arr[i];
	}
	QuickSort(arr, 0, num_of_elem - 1);
	for (int i = 0; i < num_of_elem; i++)
	{
		std::cout << arr[i] << " ";
	}
	std::cout << std::endl;
	delete[] arr;
}

