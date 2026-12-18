#include <iostream>
using namespace std;

template <typename T>
class Array
{
private:
    T* data;
    int size;
public:
    Array(int n)
    {
        size = n;
        data = new T[size];
        for (int i = 0; i < size; i++)
            data[i] = T();
    }

    ~Array()
    {
        delete[] data;
    }

    T& operator[](int index)
    {
        return data[index];
    }

    int getSize() { return size; }
};

int main()
{
    Array<int> arr(5);

    for (int i = 0; i < arr.getSize(); i++)
        arr[i] = i * 10;

    for (int i = 0; i < arr.getSize(); i++)
        cout << arr[i] << " ";

    cout << endl;
    return 0;
}