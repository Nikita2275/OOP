#include <iostream>
using namespace std;

class Fraction
{
private:
    int m, n; // числитель и знаменатель
public:
    Fraction(int m = 0, int n = 1)
    {
        this->m = m;
        this->n = n;
    }

    // оператор преобразования в int
    operator int()
    {
        return m / n;
    }

    void show()
    {
        cout << m << "/" << n << endl;
    }
};

int main()
{
    Fraction f(10, 3);
    f.show();

    int x = f; // вызов оператора преобразования
    cout << "int: " << x << endl;

    cout << "Явно: " << (int)f << endl;

    return 0;
}