#include <iostream>

long long MergeAndCount(int* arr, int* temp_arr, int left, int mid, int right) {
    int iii = left;    
    int jjj = mid + 1; 
    int kkk = left;    
    long long inv_count = 0; 
    while (iii <= mid && jjj <= right) {
        if (arr[iii] <= arr[jjj]) {
            temp_arr[kkk++] = arr[iii++];
        }
        else {
            temp_arr[kkk++] = arr[jjj++];
            inv_count += (mid - iii + 1); 
        }
    }
    while (iii <= mid) {
        temp_arr[kkk++] = arr[iii++];
    }
    while (jjj <= right) {
        temp_arr[kkk++] = arr[jjj++];
    }
    for (iii = left; iii <= right; ++iii) {
        arr[iii] = temp_arr[iii];
    }
    return inv_count;
}

long long MergeSortAndCount(int* arr, int* temp_arr, int left, int right) {
    long long inv_count = 0;
    if (left < right) {
        int mid = (left + right) / 2;
        inv_count += MergeSortAndCount(arr, temp_arr, left, mid);
        inv_count += MergeSortAndCount(arr, temp_arr, mid + 1, right);
        inv_count += MergeAndCount(arr, temp_arr, left, mid, right);
    }
    return inv_count;
}

long long CountInversions(int* arr, int size) {
    int* temp_arr = new int[size];
    for (int i = 0; i < size; ++i)
    {
        temp_arr[i] = arr[i];
    }
    long long result = MergeSortAndCount(arr, temp_arr, 0, size - 1);
    delete[] temp_arr;
    return result;
}

int main() {
    int num;
    std::cin >> num;
    int* arr = new int[num];
    for (int i = 0; i < num; ++i) {
        std::cin >> arr[i];
    }
    long long result = CountInversions(arr, num);
    std::cout << result << std::endl;
    delete[] arr;
}
