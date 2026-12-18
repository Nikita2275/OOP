#include <iostream>
using namespace std;

class Shape
{
public:
    virtual double Area() = 0;
    virtual double Perimeter() = 0;
    virtual ~Shape() {}
};

class Rectangle : public Shape
{
protected:
    double width, height;
public:
    Rectangle(double w = 0, double h = 0)
    {
        width = w;
        height = h;
    }

    double Area() override
    {
        return width * height;
    }

    double Perimeter() override
    {
        return 2 * (width + height);
    }
};

class Square : public Rectangle
{
public:
    Square(double side) : Rectangle(side, side) {}

    // можно не переопределять Area/Perimeter, но если хотим — вот так
    double Area() override
    {
        return width * width;
    }

    double Perimeter() override
    {
        return 4 * width;
    }
};

class Circle : public Shape
{
private:
    double radius;
public:
    Circle(double r) { radius = r; }
    double Area() override { return 3.14159 * radius * radius; }
    double Perimeter() override { return 2 * 3.14159 * radius; }
};

int main()
{
    Shape* shapes[3];
    shapes[0] = new Square(4);
    shapes[1] = new Rectangle(3, 5);
    shapes[2] = new Circle(2);

    for (int i = 0; i < 3; i++)
    {
        cout << "Площадь: " << shapes[i]->Area() << endl;
        cout << "Периметр: " << shapes[i]->Perimeter() << endl;
        cout << "---" << endl;
    }

    for (int i = 0; i < 3; i++)
        delete shapes[i];

    return 0;
}