#include <iostream>
#include <cmath>
using namespace std;

template <typename T>
class Vector
{
private:
    T x, y, z;
public:
    Vector(T x = 0, T y = 0, T z = 0)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    T Length()
    {
        return sqrt(x * x + y * y + z * z);
    }

    void Normalize()
    {
        T len = Length();
        if (len == 0)
        {
            cout << "Нулевой вектор нельзя нормализовать" << endl;
            return;
        }
        x = x / len;
        y = y / len;
        z = z / len;
    }

    void show()
    {
        cout << "(" << x << ", " << y << ", " << z << ")" << endl;
    }
};

int main()
{
    Vector<double> v(3, 4, 0);

    cout << "Длина: " << v.Length() << endl;
    v.Normalize();
    v.show();

    return 0;
}