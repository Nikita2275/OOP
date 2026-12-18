#include <iostream>
using namespace std;

bool isPrime(int n)
{
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

double avgPrime(int* arr, int n)
{
    if (arr == nullptr)
        throw "Массив пустой (nullptr)";
    if (n <= 0)
        throw "Некорректный размер массива";

    int sum = 0;
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (isPrime(arr[i]))
        {
            sum += arr[i];
            count++;
        }
    }

    if (count == 0)
        throw "Простых чисел нет (деление на 0)";

    return (double)sum / count;
}

int main()
{
    int a[] = { 1, 2, 3, 4, 5, 6, 7 };
    int n = 7;

    try
    {
        cout << "Среднее простых: " << avgPrime(a, n) << endl;
    }
    catch (const char* err)
    {
        cout << "Ошибка: " << err << endl;
    }

    try
    {
        cout << "Среднее простых: " << avgPrime(a, 0) << endl;
    }
    catch (const char* err)
    {
        cout << "Ошибка: " << err << endl;
    }

    return 0;
}