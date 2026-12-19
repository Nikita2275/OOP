#include <iostream>
using namespace std;

class Point
{
private:
    int x, y;

    // конструктор закрытый — напрямую создать объект нельзя
    Point(int x, int y)
    {
        this->x = x;
        this->y = y;
    }

public:
    static Point CreatePoint(int x, int y)
    {
        return Point(x, y);
    }

    void show()
    {
        cout << "Point(" << x << ", " << y << ")" << endl;
    }
};

int main()
{
    // Point p(1, 2); // ошибка — конструктор приватный

    Point p = Point::CreatePoint(3, 4);
    p.show();

    return 0;
}