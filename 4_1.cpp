#include <iostream>
using namespace std;

class Animal
{
private:
    static int count; // счётчик объектов

public:
    Animal()
    {
        count++;
    }

    Animal(const Animal& other)
    {
        count++;
    }

    ~Animal()
    {
        count--;
    }

    static int GetCount()
    {
        return count;
    }
};

int Animal::count = 0;

int main()
{
    cout << "В начале: " << Animal::GetCount() << endl;

    Animal a1;
    Animal a2;
    Animal a3;

    cout << "После создания 3 объектов: " << Animal::GetCount() << endl;

    {
        Animal a4;
        cout << "Внутри блока: " << Animal::GetCount() << endl;
    }

    cout << "После выхода из блока: " << Animal::GetCount() << endl;

    return 0;
}