#include <iostream>
#include <cstring>
using namespace std;

class String
{
private:
    char* str;
public:
    String(const char* s = "")
    {
        str = new char[strlen(s) + 1];
        strcpy(str, s);
    }

    String(const String& other)
    {
        str = new char[strlen(other.str) + 1];
        strcpy(str, other.str);
    }

    ~String()
    {
        delete[] str;
    }

    String& operator=(const String& other)
    {
        if (this == &other)
            return *this;

        delete[] str;
        str = new char[strlen(other.str) + 1];
        strcpy(str, other.str);
        return *this;
    }

    // сравнение
    bool operator==(const String& other)
    {
        return strcmp(str, other.str) == 0;
    }

    bool operator!=(const String& other)
    {
        return !(*this == other);
    }

    bool operator<(const String& other)
    {
        return strcmp(str, other.str) < 0;
    }

    bool operator>(const String& other)
    {
        return strcmp(str, other.str) > 0;
    }

    // получение символа по индексу
    char operator[](int index)
    {
        return str[index];
    }

    int length()
    {
        return strlen(str);
    }

    void show()
    {
        cout << str << endl;
    }
};

int main()
{
    String s1("hello");
    String s2("world");
    String s3("hello");

    s1.show();
    s2.show();

    if (s1 == s3)
        cout << "s1 == s3" << endl;
    else
        cout << "s1 != s3" << endl;

    if (s1 != s2)
        cout << "s1 != s2" << endl;

    cout << "s1[1] = " << s1[1] << endl;
    cout << "Длина s1 = " << s1.length() << endl;

    return 0;
}