#include <iostream>
#include <cmath>
using namespace std;

class Complex
{
private:
    double a, b; // a + b*i
public:
    Complex(double a = 0, double b = 0)
    {
        this->a = a;
        this->b = b;
    }

    Complex operator+(const Complex& other)
    {
        return Complex(a + other.a, b + other.b);
    }

    Complex operator-(const Complex& other)
    {
        return Complex(a - other.a, b - other.b);
    }

    Complex operator*(const Complex& other)
    {
        // (a+bi)(c+di) = (ac - bd) + (ad + bc)i
        double real = a * other.a - b * other.b;
        double imag = a * other.b + b * other.a;
        return Complex(real, imag);
    }

    Complex operator/(const Complex& other)
    {
        // (a+bi)/(c+di) = ((ac+bd) + (bc-ad)i) / (c^2+d^2)
        double denom = other.a * other.a + other.b * other.b;
        if (denom == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return Complex(0, 0);
        }
        double real = (a * other.a + b * other.b) / denom;
        double imag = (b * other.a - a * other.b) / denom;
        return Complex(real, imag);
    }

    bool operator==(const Complex& other)
    {
        return (a == other.a) && (b == other.b);
    }

    void show()
    {
        if (b >= 0)
            cout << a << " + " << b << "i" << endl;
        else
            cout << a << " - " << -b << "i" << endl;
    }
};

int main()
{
    Complex c1(2, 3);
    Complex c2(1, -4);

    cout << "c1 = ";
    c1.show();

    cout << "c2 = ";
    c2.show();

    cout << "c1 + c2 = ";
    (c1 + c2).show();

    cout << "c1 - c2 = ";
    (c1 - c2).show();

    cout << "c1 * c2 = ";
    (c1 * c2).show();

    cout << "c1 / c2 = ";
    (c1 / c2).show();

    Complex c3(2, 3);
    if (c1 == c3)
        cout << "c1 == c3: да" << endl;
    else
        cout << "c1 == c3: нет" << endl;

    if (c1 == c2)
        cout << "c1 == c2: да" << endl;
    else
        cout << "c1 == c2: нет" << endl;

    return 0;
}