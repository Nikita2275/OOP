#include <iostream>
#include <cmath>
using namespace std;

struct Roots
{
    bool exists;     // есть ли корни
    double x1, x2;
};

class Quadratic
{
private:
    double a, b, c;
public:
    Quadratic(double a, double b, double c)
    {
        this->a = a;
        this->b = b;
        this->c = c;
    }

    Roots operator()()
    {
        Roots r;

        if (a == 0)
        {
            r.exists = false;
            return r;
        }

        double d = b * b - 4 * a * c;

        if (d < 0)
        {
            r.exists = false;
            return r;
        }

        r.exists = true;
        r.x1 = (-b + sqrt(d)) / (2 * a);
        r.x2 = (-b - sqrt(d)) / (2 * a);
        return r;
    }
};

int main()
{
    Quadratic q1(1, -3, 2); // x^2 - 3x + 2 = 0 -> x1=2, x2=1
    Roots r = q1();

    if (r.exists)
        cout << "Корни: " << r.x1 << " и " << r.x2 << endl;
    else
        cout << "Корней нет" << endl;

    Quadratic q2(1, 0, 1); // нет корней
    r = q2();
    if (r.exists)
        cout << "Корни: " << r.x1 << " и " << r.x2 << endl;
    else
        cout << "Корней нет" << endl;

    return 0;
}