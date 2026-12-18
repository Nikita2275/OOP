#include <iostream>
#include <string>
using namespace std;

class IHuman
{
public:
    virtual string Info() = 0;
    virtual ~IHuman() {}
};

class Human : public IHuman
{
protected:
    string name;
    int age;
public:
    Human(string name, int age)
    {
        this->name = name;
        this->age = age;
    }

    string Info() override
    {
        return "Человек: " + name + ", возраст: " + to_string(age);
    }
};

class Student : public Human
{
private:
    string course;
public:
    Student(string name, int age, string course) : Human(name, age)
    {
        this->course = course;
    }

    string Info() override
    {
        return "Студент: " + name + ", возраст: " + to_string(age) +
            ", курс: " + course;
    }
};

class Teacher : public Human
{
private:
    string position;
public:
    Teacher(string name, int age, string position) : Human(name, age)
    {
        this->position = position;
    }

    string Info() override
    {
        return "Преподаватель: " + name + ", возраст: " + to_string(age) +
            ", должность: " + position;
    }
};

int main()
{
    IHuman* people[3];
    people[0] = new Human("Иван", 30);
    people[1] = new Student("Алексей", 20, "2 курс");
    people[2] = new Teacher("Мария", 45, "доцент");

    for (int i = 0; i < 3; i++)
        cout << people[i]->Info() << endl;

    for (int i = 0; i < 3; i++)
        delete people[i];

    return 0;
}