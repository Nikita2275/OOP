#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T, int N>
class StaticArray
{
private:
    T arr[N];
public:
    T& operator[](int index)
    {
        if (index < 0 || index >= N)
            throw out_of_range("Индекс вне границ массива");
        return arr[index];
    }

    int size() { return N; }
};

int main()
{
    StaticArray<int, 5> a;

    try
    {
        for (int i = 0; i < a.size(); i++)
            a[i] = i + 1;

        cout << "a[2] = " << a[2] << endl;
        cout << "a[10] = " << a[10] << endl; // вызовет исключение
    }
    catch (const out_of_range& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}