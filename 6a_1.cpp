#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Shape
{
public:
    virtual double Area() = 0;
    virtual double Perimeter() = 0;
    virtual ~Shape() {}
};

class Square : public Shape
{
private:
    double side;
public:
    Square(double side) { this->side = side; }
    double Area() override { return side * side; }
    double Perimeter() override { return 4 * side; }
};

class Rectangle : public Shape
{
private:
    double width, height;
public:
    Rectangle(double w, double h) { width = w; height = h; }
    double Area() override { return width * height; }
    double Perimeter() override { return 2 * (width + height); }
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

class Animal
{
protected:
    string name;
    int age;
public:
    Animal(string name, int age)
    {
        this->name = name;
        this->age = age;
    }

    virtual void SayHello()
    {
        cout << "Животное: " << name << ", возраст: " << age << endl;
    }

    virtual ~Animal() {}
};

class Cat : public Animal
{
public:
    Cat(string name, int age) : Animal(name, age) {}
    void SayHello() override
    {
        cout << "Кошка: Привет, меня зовут " << name << ", мне " << age << " лет." << endl;
    }
};

class Dog : public Animal
{
public:
    Dog(string name, int age) : Animal(name, age) {}
    void SayHello() override
    {
        cout << "Собака: Привет, меня зовут " << name << ", мне " << age << " лет." << endl;
    }
};

class Duck : public Animal
{
public:
    Duck(string name, int age) : Animal(name, age) {}
    void SayHello() override
    {
        cout << "Утка: Привет, меня зовут " << name << ", мне " << age << " лет." << endl;
    }
};

int main()
{
    cout << "--- Фигуры ---" << endl;
    vector<Shape*> shapes;
    shapes.push_back(new Square(4));
    shapes.push_back(new Rectangle(3, 5));
    shapes.push_back(new Circle(2));

    for (int i = 0; i < (int)shapes.size(); i++)
    {
        cout << "Площадь: " << shapes[i]->Area() << endl;
        cout << "Периметр: " << shapes[i]->Perimeter() << endl;
        cout << "---" << endl;
    }

    for (int i = 0; i < (int)shapes.size(); i++)
        delete shapes[i];

    cout << "--- Животные ---" << endl;
    vector<Animal*> animals;
    animals.push_back(new Cat("Barsik", 3));
    animals.push_back(new Dog("Rex", 5));
    animals.push_back(new Duck("Donald", 2));

    for (int i = 0; i < (int)animals.size(); i++)
        animals[i]->SayHello();

    for (int i = 0; i < (int)animals.size(); i++)
        delete animals[i];

    return 0;
}