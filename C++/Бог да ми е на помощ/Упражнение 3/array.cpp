
#include <iostream>

using namespace std;

template <typename T>
void printArray(const T *arr, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        cout << arr[i] << ' ';
    }

    cout << '\n';
}

template <typename T>
T sumArray(const T *arr, size_t n)
{
    T sum = T{};

    for (size_t i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    return sum;
}

template <typename T, size_t N>
size_t arraySize(const T (&arr)[N])
{
    return N;
}

int main()
{
    int nums[] = {4, 8, 15, 16, 23, 42};
    double vals[] = {1.5, 2.5};

    printArray(nums, arraySize(nums));
    cout << sumArray(vals, arraySize(vals)) << '\n';
    cout << arraySize(nums) << '\n';

    return 0;
}
