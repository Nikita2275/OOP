#include <iostream>
#include <cmath>
using namespace std;

class Vector2D
{
private:
    double x, y;
public:
    Vector2D(double x = 0, double y = 0)
    {
        this->x = x;
        this->y = y;
    }

    double Length()
    {
        return sqrt(x * x + y * y);
    }

    Vector2D Normalize()
    {
        double len = Length();
        if (len == 0)
        {
            cout << "Нулевой вектор нормализовать нельзя" << endl;
            return Vector2D(0, 0);
        }
        return Vector2D(x / len, y / len);
    }

    Vector2D operator+(const Vector2D& other)
    {
        return Vector2D(x + other.x, y + other.y);
    }

    Vector2D operator-(const Vector2D& other)
    {
        return Vector2D(x - other.x, y - other.y);
    }

    Vector2D operator*(double k)
    {
        return Vector2D(x * k, y * k);
    }

    Vector2D operator/(double k)
    {
        if (k == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return Vector2D(0, 0);
        }
        return Vector2D(x / k, y / k);
    }

    void show()
    {
        cout << "Vector2D(" << x << ", " << y << ")" << endl;
    }
};

int main()
{
    Vector2D a(3, 4);
    Vector2D b(1, 2);

    a.show();
    cout << "Длина a: " << a.Length() << endl;

    Vector2D n = a.Normalize();
    n.show();

    Vector2D sum = a + b;
    sum.show();

    Vector2D diff = a - b;
    diff.show();

    Vector2D mul = a * 2;
    mul.show();

    Vector2D div = a / 2;
    div.show();

    return 0;
}