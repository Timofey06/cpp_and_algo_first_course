#include <iostream>

int* Merge(const int* const kArr1, const int* const kArr2, const int& len1, const int& len2) {
	int right = 0;
	int left = 0;
	int* tmp = new int[len1 + len2];
	while (left < len1 && right < len2)
	{
		if (kArr1[left] < kArr2[right])
		{
			tmp[left + right] = kArr1[left];
			++left;
		} else {
			tmp[left + right] = kArr2[right];
			++right;
		}
	}
	while (left < len1)
	{
		tmp[left + right] = kArr1[left];
		++left;
	}
	while (right < len2)
	{
		tmp[left + right] = kArr2[right];
		++right;
	}
	delete[] kArr1;
	delete[] kArr2;
	return tmp;
}

int* MergeSort(int* arr, const int& lenght) {
	if (lenght == 1)
	{
		return new int[1] {arr[0]};
	}
	int* mid = arr + lenght / 2;
	int* left = MergeSort(arr, lenght / 2);
	int* right = MergeSort(mid, lenght - lenght / 2);

	return Merge(left, right, lenght / 2, lenght - lenght / 2);
}

int main()
{
	int num_of_arr;
	int num_of_elem;
	std::cin >> num_of_arr >> num_of_elem;
	int* arr = new int[num_of_arr * num_of_elem];
	for (int i = 0; i < num_of_arr * num_of_elem; i++)
	{
		std::cin >> arr[i];
		
	}
	int* ans = MergeSort(arr, num_of_arr * num_of_elem);
	delete[] arr;
	for (int i = 0; i < num_of_arr * num_of_elem; i++)
	{
		std::cout << ans[i] << " ";
	}
	delete[] ans;
}
