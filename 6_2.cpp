#include <iostream>
#include <string>
using namespace std;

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
        cout << "Я животное: " << name << ", возраст: " << age << endl;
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
    Animal* animals[3];
    animals[0] = new Cat("Barsik", 3);
    animals[1] = new Dog("Rex", 5);
    animals[2] = new Duck("Donald", 2);

    for (int i = 0; i < 3; i++)
        animals[i]->SayHello();

    for (int i = 0; i < 3; i++)
        delete animals[i];

    return 0;
}