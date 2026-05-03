#include <iostream>


void DebugArrayPrint(int* arr, int left, int right) {
	for (int i = left; i < right + 1; ++i)
	{
		std::cout << arr[i] << " ";
	}
	std::cout << std::endl;
}

int PivotArrayShuffle(int* arr, int left, int right, int pivot) {
	bool flag = true;
	int i = (left - 1);

	for (int j = left; j <= right - 1; j++) {

		if (arr[j] < pivot) {
			i++;
			std::swap(arr[i], arr[j]);

		}
		else if (arr[j] == pivot && flag)
		{
			i++;
			std::swap(arr[i], arr[j]);
			flag = false;
		}
		else if (arr[j] == pivot && !flag)
		{
			flag = true;
		}
	}
	std::swap(arr[i + 1], arr[right]);
	return i + 1;
}


int FindPivot(int* arr, int left, int right);

int QuickSelect(int* arr, int left, int right, int k_por) {
	int pivot = FindPivot(arr, left, right);
	int i = PivotArrayShuffle(arr, left, right, pivot);
	if (k_por == i)
	{
		return arr[i];
	}
	else if (k_por<i)
	{
		return QuickSelect(arr, left, i - 1, k_por);
	}
	return QuickSelect(arr, i + 1, right, k_por - i);

}

int FindPivot(int* arr, int left, int right) {
	int lenght = right - left + 1;
	int len = (lenght % 5 == 0) ? (lenght / 5) : (lenght / 5 + 1);
	int** median_arr = new int* [len] {new int[5] {0}};
	int ind;
	for (int i = 0; i < len; i++)
	{
		for (int j = 0; j < 5; j++)
		{
			ind = (i - 1) * 5 + j;
			if (ind <= right)
			{
				median_arr[i][j] = arr[ind];
			}
			break;
			
		}
	}
	for (int i = 0; i < len - 1; i++)
	{
		BubbleSort(median_arr[i], 0, 5);
	}
	if (ind%5==1 || ind%5==2)
	{
		median_arr[len - 1][2] = median_arr[len - 1][0];
	}

	int* res = new int[len]

}

void BubbleSort(int* arr, int left, int right) {
	for (int i = left; i < right; i++)
	{
		for (int j = left; j < right - 1; j++)
		{
			if (arr[j] > arr[j+1] )
			{
				std::swap(arr[j], arr[j + 1]);
			}
		}
	}
}

void QuickSort(int* arr, int left, int right) {
	if (left >= right)
	{
		return;
	}
    int pivot = FindPivot(arr,left,right);
	int i = PivotArrayShuffle(arr, left, right, pivot);
	DebugArrayPrint(arr, left, right);
	QuickSort(arr, left, i - 1);
	QuickSort(arr, i + 1, right);
}






int main()
{
	int* test_arr = new int[10] {0};
	for (int i = 0; i < 10; i++)
	{
		std::cin >> test_arr[i];
	}
	QuickSort(test_arr, 0, 9); 
	DebugArrayPrint(test_arr, 0, 9);

}

