#include <iostream>
using namespace std;

class Integer
{
private:
    int value;
public:
    Integer(int v = 0)
    {
        value = v;
    }

    Integer operator+(const Integer& other)
    {
        return Integer(value + other.value);
    }

    Integer operator-(const Integer& other)
    {
        return Integer(value - other.value);
    }

    Integer operator*(const Integer& other)
    {
        return Integer(value * other.value);
    }

    Integer operator/(const Integer& other)
    {
        if (other.value == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return Integer(0);
        }
        return Integer(value / other.value);
    }

    // префиксный ++
    Integer& operator++()
    {
        value++;
        return *this;
    }

    // постфиксный ++
    Integer operator++(int)
    {
        Integer temp = *this;
        value++;
        return temp;
    }

    // префиксный --
    Integer& operator--()
    {
        value--;
        return *this;
    }

    // постфиксный --
    Integer operator--(int)
    {
        Integer temp = *this;
        value--;
        return temp;
    }

    void show()
    {
        cout << value << endl;
    }
};

int main()
{
    Integer a(10);

    cout << "Начальное: ";
    a.show();

    cout << "++a: ";
    (++a).show();

    cout << "a++: ";
    (a++).show();
    cout << "после a++: ";
    a.show();

    cout << "--a: ";
    (--a).show();

    cout << "a--: ";
    (a--).show();
    cout << "после a--: ";
    a.show();

    return 0;
}