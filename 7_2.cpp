#include <iostream>
using namespace std;

template <typename T>
class Point
{
private:
    T x, y;
public:
    Point(T x = 0, T y = 0)
    {
        this->x = x;
        this->y = y;
    }

    T getX() { return x; }
    T getY() { return y; }

    void setX(T x) { this->x = x; }
    void setY(T y) { this->y = y; }

    void show()
    {
        cout << "(" << x << ", " << y << ")" << endl;
    }
};

int main()
{
    Point<int> p1(2, 3);
    Point<double> p2(1.5, 2.5);

    p1.show();
    p2.show();

    return 0;
}