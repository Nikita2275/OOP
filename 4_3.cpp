#include <iostream>
#include <string>
using namespace std;

class Cat;

class Mouse
{
private:
    string name;

public:
    Mouse(string name)
    {
        this->name = name;
    }

    void SayHello(Cat& cat);

    friend class Cat;
};

class Cat
{
private:
    string name;

public:
    Cat(string name)
    {
        this->name = name;
    }

    void SayHello(Mouse& mouse)
    {
        cout << "Hello, my name is " << name
            << ". I am friend " << mouse.name << endl;
    }

    friend class Mouse;
};

void Mouse::SayHello(Cat& cat)
{
    cout << "Hello, my name is " << name
        << ". I am friend " << cat.name << endl;
}

int main()
{
    Cat cat("Barsik");
    Mouse mouse("Jerry");

    cat.SayHello(mouse);
    mouse.SayHello(cat);

    return 0;
}