#include <iostream>
using namespace std;

template <typename T>
T power(T base, int exp)
{
    if (exp == 0)
        return 1;

    bool neg = false;
    if (exp < 0)
    {
        neg = true;
        exp = -exp;
    }

    T result = 1;
    for (int i = 0; i < exp; i++)
    {
        result = result * base;
    }

    if (neg)
        return 1 / result;
    else
        return result;
}

int main()
{
    cout << power(2, 3) << endl;        // int
    cout << power(2.5, 2) << endl;      // double
    cout << power(2.0, -2) << endl;     // отрицательная степень
    cout << power(3.0f, 0) << endl;     // float, степень 0
    return 0;
}