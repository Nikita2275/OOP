#include <iostream>
#include <string>
using namespace std;

class ICar
{
public:
    virtual string Info() = 0;
    virtual ~ICar() {}
};

class Car : public ICar
{
protected:
    string brand;
    int year;
    string color;
public:
    Car(string brand, int year, string color)
    {
        this->brand = brand;
        this->year = year;
        this->color = color;
    }

    string Info() override
    {
        return "Машина: " + brand + ", год: " + to_string(year) +
            ", цвет: " + color;
    }
};

class Sedan : public Car
{
private:
    int trunkVolume;
public:
    Sedan(string brand, int year, string color, int trunk) : Car(brand, year, color)
    {
        trunkVolume = trunk;
    }

    string Info() override
    {
        return "Седан: " + brand + ", год: " + to_string(year) +
            ", цвет: " + color + ", объём багажника: " + to_string(trunkVolume);
    }
};

class Truck : public Car
{
private:
    int capacity;
public:
    Truck(string brand, int year, string color, int capacity) : Car(brand, year, color)
    {
        this->capacity = capacity;
    }

    string Info() override
    {
        return "Грузовик: " + brand + ", год: " + to_string(year) +
            ", цвет: " + color + ", грузоподъёмность: " + to_string(capacity);
    }
};

class SportsCar : public Car
{
private:
    int maxSpeed;
public:
    SportsCar(string brand, int year, string color, int speed) : Car(brand, year, color)
    {
        maxSpeed = speed;
    }

    string Info() override
    {
        return "Спорткар: " + brand + ", год: " + to_string(year) +
            ", цвет: " + color + ", макс. скорость: " + to_string(maxSpeed);
    }
};

int main()
{
    ICar* cars[3];
    cars[0] = new Sedan("Toyota", 2020, "синий", 500);
    cars[1] = new Truck("Volvo", 2018, "белый", 15000);
    cars[2] = new SportsCar("Ferrari", 2022, "красный", 320);

    for (int i = 0; i < 3; i++)
        cout << cars[i]->Info() << endl;

    for (int i = 0; i < 3; i++)
        delete cars[i];

    return 0;
}