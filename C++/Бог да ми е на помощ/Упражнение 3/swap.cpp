#include <iostream>
#include <string>

using namespace std;

template <typename T>
void mySwap(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}

template <typename T>
T maxOf(const T &a, const T &b)
{
    return (a > b) ? a : b;
}

template <typename T>
T minOf(const T &a, const T &b)
{
    return (a < b) ? a : b;
}

int main()
{
    int a = 3, b = 8;

    mySwap(a, b);
    cout << a << ' ' << b << endl;

    cout << maxOf(2.5, 1.5) << endl;

    cout << minOf(string("pear"), string("apple")) << endl;

    return 0;
}