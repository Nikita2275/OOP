#include <iostream>

using namespace std;

int main()
{
    cout << "Guseinov Nikita || 2МОАИС" << endl;
}

/*
Шаблонная функция для вычисления степени (в т.ч. отрицательной)
#include <iostream>
using namespace std;

template <typename T>
T power(T base, int exp)
{
    if (exp == 0)
        return 1;

    bool neg = false;
    if (exp < 0)
    {
        neg = true;
        exp = -exp;
    }

    T result = 1;
    for (int i = 0; i < exp; i++)
    {
        result = result * base;
    }

    if (neg)
        return 1 / result;
    else
        return result;
}

int main()
{
    cout << power(2, 3) << endl;        // int
    cout << power(2.5, 2) << endl;      // double
    cout << power(2.0, -2) << endl;     // отрицательная степень
    cout << power(3.0f, 0) << endl;     // float, степень 0
    return 0;
}

--------------------------------------------------------------------------------

Шаблонный класс Point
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

--------------------------------------------------------------------------------

Шаблонный класс Vector с Length и Normalize
#include <iostream>
#include <cmath>
using namespace std;

template <typename T>
class Vector
{
private:
    T x, y, z;
public:
    Vector(T x = 0, T y = 0, T z = 0)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    T Length()
    {
        return sqrt(x * x + y * y + z * z);
    }

    void Normalize()
    {
        T len = Length();
        if (len == 0)
        {
            cout << "Нулевой вектор нельзя нормализовать" << endl;
            return;
        }
        x = x / len;
        y = y / len;
        z = z / len;
    }

    void show()
    {
        cout << "(" << x << ", " << y << ", " << z << ")" << endl;
    }
};

int main()
{
    Vector<double> v(3, 4, 0);

    cout << "Длина: " << v.Length() << endl;
    v.Normalize();
    v.show();

    return 0;
}

--------------------------------------------------------------------------------

Шаблонный класс Array с доступом через []
#include <iostream>
using namespace std;

template <typename T>
class Array
{
private:
    T* data;
    int size;
public:
    Array(int n)
    {
        size = n;
        data = new T[size];
        for (int i = 0; i < size; i++)
            data[i] = T();
    }

    ~Array()
    {
        delete[] data;
    }

    T& operator[](int index)
    {
        return data[index];
    }

    int getSize() { return size; }
};

int main()
{
    Array<int> arr(5);

    for (int i = 0; i < arr.getSize(); i++)
        arr[i] = i * 10;

    for (int i = 0; i < arr.getSize(); i++)
        cout << arr[i] << " ";

    cout << endl;
    return 0;
}
*/

/*
Среднее арифметическое простых чисел с обработкой ошибок
#include <iostream>
using namespace std;

bool isPrime(int n)
{
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

double avgPrime(int* arr, int n)
{
    if (arr == nullptr)
        throw "Массив пустой (nullptr)";
    if (n <= 0)
        throw "Некорректный размер массива";

    int sum = 0;
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (isPrime(arr[i]))
        {
            sum += arr[i];
            count++;
        }
    }

    if (count == 0)
        throw "Простых чисел нет (деление на 0)";

    return (double)sum / count;
}

int main()
{
    int a[] = {1, 2, 3, 4, 5, 6, 7};
    int n = 7;

    try
    {
        cout << "Среднее простых: " << avgPrime(a, n) << endl;
    }
    catch (const char* err)
    {
        cout << "Ошибка: " << err << endl;
    }

    try
    {
        cout << "Среднее простых: " << avgPrime(a, 0) << endl;
    }
    catch (const char* err)
    {
        cout << "Ошибка: " << err << endl;
    }

    return 0;
}

--------------------------------------------------------------------------------

Класс-обертка над статическим массивом с проверкой индекса
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T, int N>
class StaticArray
{
private:
    T arr[N];
public:
    T& operator[](int index)
    {
        if (index < 0 || index >= N)
            throw out_of_range("Индекс вне границ массива");
        return arr[index];
    }

    int size() { return N; }
};

int main()
{
    StaticArray<int, 5> a;

    try
    {
        for (int i = 0; i < a.size(); i++)
            a[i] = i + 1;

        cout << "a[2] = " << a[2] << endl;
        cout << "a[10] = " << a[10] << endl; // вызовет исключение
    }
    catch (const out_of_range& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}

--------------------------------------------------------------------------------

Преобразование строки в число без встроенных функций
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class ConvertException : public logic_error
{
public:
    ConvertException(const string& msg) : logic_error(msg) {}
};

int strToInt(const string& s)
{
    if (s.empty())
        throw ConvertException("Пустая строка");

    int start = 0;
    bool neg = false;

    if (s[0] == '-')
    {
        neg = true;
        start = 1;
    }
    else if (s[0] == '+')
    {
        start = 1;
    }

    if (start >= (int)s.size())
        throw ConvertException("Нет цифр в строке");

    int result = 0;
    for (int i = start; i < (int)s.size(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            throw ConvertException("Недопустимый символ: " + string(1, s[i]));

        result = result * 10 + (s[i] - '0');
    }

    if (neg) result = -result;
    return result;
}

int main()
{
    string tests[] = {"123", "-45", "12a3", "", "-"};

    for (int i = 0; i < 5; i++)
    {
        try
        {
            cout << "\"" << tests[i] << "\" -> " << strToInt(tests[i]) << endl;
        }
        catch (const ConvertException& e)
        {
            cout << "\"" << tests[i] << "\" -> Ошибка: " << e.what() << endl;
        }
    }

    return 0;
}

--------------------------------------------------------------------------------

Проверка правильной записи номера мобильного телефона
#include <iostream>
#include <string>
#include <exception>
using namespace std;

class EmptyNumberException : public exception
{
public:
    const char* what() const noexcept override { return "Номер пустой"; }
};

class LengthException : public exception
{
public:
    const char* what() const noexcept override { return "Неверная длина номера"; }
};

class FormatException : public exception
{
public:
    const char* what() const noexcept override { return "Неверный формат (ожидается +7XXXXXXXXXX или 8XXXXXXXXXX)"; }
};

class DigitException : public exception
{
public:
    const char* what() const noexcept override { return "Номер содержит не цифры"; }
};

bool checkPhone(const string& phone)
{
    if (phone.empty())
        throw EmptyNumberException();

    // Ожидаем: +7 и 10 цифр (12 символов) или 8 и 10 цифр (11 символов)
    if (phone[0] == '+')
    {
        if (phone.size() != 12)
            throw LengthException();
        if (phone[1] != '7')
            throw FormatException();

        for (int i = 2; i < (int)phone.size(); i++)
            if (phone[i] < '0' || phone[i] > '9')
                throw DigitException();
    }
    else if (phone[0] == '8')
    {
        if (phone.size() != 11)
            throw LengthException();

        for (int i = 1; i < (int)phone.size(); i++)
            if (phone[i] < '0' || phone[i] > '9')
                throw DigitException();
    }
    else
    {
        throw FormatException();
    }

    return true;
}

int main()
{
    string phones[] = {
        "+79123456789",
        "89123456789",
        "",
        "+7912345",
        "+89123456789",
        "+79123a56789",
        "79123456789"
    };

    for (int i = 0; i < 7; i++)
    {
        try
        {
            checkPhone(phones[i]);
            cout << phones[i] << " -> номер корректный" << endl;
        }
        catch (const EmptyNumberException& e)
        {
            cout << phones[i] << " -> " << e.what() << endl;
        }
        catch (const LengthException& e)
        {
            cout << phones[i] << " -> " << e.what() << endl;
        }
        catch (const FormatException& e)
        {
            cout << phones[i] << " -> " << e.what() << endl;
        }
        catch (const DigitException& e)
        {
            cout << phones[i] << " -> " << e.what() << endl;
        }
    }

    return 0;
}
*/

/*
4_1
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

4_2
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

4_3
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
*/

/*
5_1
#include <iostream>
using namespace std;

class Integer
{
private:
    int value;
public:
    Integer(int v = 0)
    {
        value = v;
    }

    Integer operator+(const Integer& other)
    {
        return Integer(value + other.value);
    }

    Integer operator-(const Integer& other)
    {
        return Integer(value - other.value);
    }

    Integer operator*(const Integer& other)
    {
        return Integer(value * other.value);
    }

    Integer operator/(const Integer& other)
    {
        if (other.value == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return Integer(0);
        }
        return Integer(value / other.value);
    }

    void show()
    {
        cout << value << endl;
    }
};

int main()
{
    Integer a(10), b(3);

    Integer c = a + b;
    c.show();

    c = a - b;
    c.show();

    c = a * b;
    c.show();

    c = a / b;
    c.show();

    return 0;
}

5_2
#include <iostream>
#include <cmath>
using namespace std;

class Vector2D
{
private:
    double x, y;
public:
    Vector2D(double x = 0, double y = 0)
    {
        this->x = x;
        this->y = y;
    }

    double Length()
    {
        return sqrt(x * x + y * y);
    }

    Vector2D Normalize()
    {
        double len = Length();
        if (len == 0)
        {
            cout << "Нулевой вектор нормализовать нельзя" << endl;
            return Vector2D(0, 0);
        }
        return Vector2D(x / len, y / len);
    }

    Vector2D operator+(const Vector2D& other)
    {
        return Vector2D(x + other.x, y + other.y);
    }

    Vector2D operator-(const Vector2D& other)
    {
        return Vector2D(x - other.x, y - other.y);
    }

    Vector2D operator*(double k)
    {
        return Vector2D(x * k, y * k);
    }

    Vector2D operator/(double k)
    {
        if (k == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return Vector2D(0, 0);
        }
        return Vector2D(x / k, y / k);
    }

    void show()
    {
        cout << "Vector2D(" << x << ", " << y << ")" << endl;
    }
};

int main()
{
    Vector2D a(3, 4);
    Vector2D b(1, 2);

    a.show();
    cout << "Длина a: " << a.Length() << endl;

    Vector2D n = a.Normalize();
    n.show();

    Vector2D sum = a + b;
    sum.show();

    Vector2D diff = a - b;
    diff.show();

    Vector2D mul = a * 2;
    mul.show();

    Vector2D div = a / 2;
    div.show();

    return 0;
}

5_3
#include <iostream>
using namespace std;

class Matrix
{
private:
    int rows, cols;
    int data[10][10]; // для простоты фиксированный размер
public:
    Matrix(int r = 2, int c = 2)
    {
        rows = r;
        cols = c;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = 0;
    }

    int GetItem(int i, int j)
    {
        return data[i][j];
    }

    void SetItem(int i, int j, int val)
    {
        data[i][j] = val;
    }

    Matrix operator+(const Matrix& other)
    {
        Matrix res(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                res.data[i][j] = data[i][j] + other.data[i][j];
        return res;
    }

    Matrix operator-(const Matrix& other)
    {
        Matrix res(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                res.data[i][j] = data[i][j] - other.data[i][j];
        return res;
    }

    Matrix operator*(const Matrix& other)
    {
        Matrix res(rows, other.cols);
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < other.cols; j++)
            {
                int sum = 0;
                for (int k = 0; k < cols; k++)
                    sum += data[i][k] * other.data[k][j];
                res.data[i][j] = sum;
            }
        }
        return res;
    }

    Matrix operator*(int k)
    {
        Matrix res(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                res.data[i][j] = data[i][j] * k;
        return res;
    }

    Matrix operator/(int k)
    {
        Matrix res(rows, cols);
        if (k == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return res;
        }
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                res.data[i][j] = data[i][j] / k;
        return res;
    }

    void show()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
                cout << data[i][j] << " ";
            cout << endl;
        }
    }
};

int main()
{
    Matrix a(2, 2), b(2, 2);

    a.SetItem(0, 0, 1); a.SetItem(0, 1, 2);
    a.SetItem(1, 0, 3); a.SetItem(1, 1, 4);

    b.SetItem(0, 0, 5); b.SetItem(0, 1, 6);
    b.SetItem(1, 0, 7); b.SetItem(1, 1, 8);

    cout << "A:" << endl;
    a.show();

    cout << "B:" << endl;
    b.show();

    cout << "A + B:" << endl;
    (a + b).show();

    cout << "A - B:" << endl;
    (a - b).show();

    cout << "A * B:" << endl;
    (a * b).show();

    cout << "A * 2:" << endl;
    (a * 2).show();

    cout << "A / 2:" << endl;
    (a / 2).show();

    cout << "GetItem(1, 0) = " << a.GetItem(1, 0) << endl;

    return 0;
}

5_4
#include <iostream>
#include <cmath>
using namespace std;

class Complex
{
private:
    double a, b; // a + b*i
public:
    Complex(double a = 0, double b = 0)
    {
        this->a = a;
        this->b = b;
    }

    Complex operator+(const Complex& other)
    {
        return Complex(a + other.a, b + other.b);
    }

    Complex operator-(const Complex& other)
    {
        return Complex(a - other.a, b - other.b);
    }

    Complex operator*(const Complex& other)
    {
        // (a+bi)(c+di) = (ac - bd) + (ad + bc)i
        double real = a * other.a - b * other.b;
        double imag = a * other.b + b * other.a;
        return Complex(real, imag);
    }

    Complex operator/(const Complex& other)
    {
        // (a+bi)/(c+di) = ((ac+bd) + (bc-ad)i) / (c^2+d^2)
        double denom = other.a * other.a + other.b * other.b;
        if (denom == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return Complex(0, 0);
        }
        double real = (a * other.a + b * other.b) / denom;
        double imag = (b * other.a - a * other.b) / denom;
        return Complex(real, imag);
    }

    bool operator==(const Complex& other)
    {
        return (a == other.a) && (b == other.b);
    }

    void show()
    {
        if (b >= 0)
            cout << a << " + " << b << "i" << endl;
        else
            cout << a << " - " << -b << "i" << endl;
    }
};

int main()
{
    Complex c1(2, 3);
    Complex c2(1, -4);

    cout << "c1 = ";
    c1.show();

    cout << "c2 = ";
    c2.show();

    cout << "c1 + c2 = ";
    (c1 + c2).show();

    cout << "c1 - c2 = ";
    (c1 - c2).show();

    cout << "c1 * c2 = ";
    (c1 * c2).show();

    cout << "c1 / c2 = ";
    (c1 / c2).show();

    Complex c3(2, 3);
    if (c1 == c3)
        cout << "c1 == c3: да" << endl;
    else
        cout << "c1 == c3: нет" << endl;

    if (c1 == c2)
        cout << "c1 == c2: да" << endl;
    else
        cout << "c1 == c2: нет" << endl;

    return 0;
}

5a_1
#include <iostream>
using namespace std;

class Integer
{
private:
    int value;
public:
    Integer(int v = 0)
    {
        value = v;
    }

    Integer operator+(const Integer& other)
    {
        return Integer(value + other.value);
    }

    Integer operator-(const Integer& other)
    {
        return Integer(value - other.value);
    }

    Integer operator*(const Integer& other)
    {
        return Integer(value * other.value);
    }

    Integer operator/(const Integer& other)
    {
        if (other.value == 0)
        {
            cout << "Ошибка: деление на 0" << endl;
            return Integer(0);
        }
        return Integer(value / other.value);
    }

    // префиксный ++
    Integer& operator++()
    {
        value++;
        return *this;
    }

    // постфиксный ++
    Integer operator++(int)
    {
        Integer temp = *this;
        value++;
        return temp;
    }

    // префиксный --
    Integer& operator--()
    {
        value--;
        return *this;
    }

    // постфиксный --
    Integer operator--(int)
    {
        Integer temp = *this;
        value--;
        return temp;
    }

    void show()
    {
        cout << value << endl;
    }
};

int main()
{
    Integer a(10);

    cout << "Начальное: ";
    a.show();

    cout << "++a: ";
    (++a).show();

    cout << "a++: ";
    (a++).show();
    cout << "после a++: ";
    a.show();

    cout << "--a: ";
    (--a).show();

    cout << "a--: ";
    (a--).show();
    cout << "после a--: ";
    a.show();

    return 0;
}

5a_2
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

5a_3
#include <iostream>
#include <cmath>
using namespace std;

struct Roots
{
    bool exists;     // есть ли корни
    double x1, x2;
};

class Quadratic
{
private:
    double a, b, c;
public:
    Quadratic(double a, double b, double c)
    {
        this->a = a;
        this->b = b;
        this->c = c;
    }

    Roots operator()()
    {
        Roots r;

        if (a == 0)
        {
            r.exists = false;
            return r;
        }

        double d = b * b - 4 * a * c;

        if (d < 0)
        {
            r.exists = false;
            return r;
        }

        r.exists = true;
        r.x1 = (-b + sqrt(d)) / (2 * a);
        r.x2 = (-b - sqrt(d)) / (2 * a);
        return r;
    }
};

int main()
{
    Quadratic q1(1, -3, 2); // x^2 - 3x + 2 = 0 -> x1=2, x2=1
    Roots r = q1();

    if (r.exists)
        cout << "Корни: " << r.x1 << " и " << r.x2 << endl;
    else
        cout << "Корней нет" << endl;

    Quadratic q2(1, 0, 1); // нет корней
    r = q2();
    if (r.exists)
        cout << "Корни: " << r.x1 << " и " << r.x2 << endl;
    else
        cout << "Корней нет" << endl;

    return 0;
}

5a_4
#include <iostream>
using namespace std;

class Fraction
{
private:
    int m, n; // числитель и знаменатель
public:
    Fraction(int m = 0, int n = 1)
    {
        this->m = m;
        this->n = n;
    }

    // оператор преобразования в int
    operator int()
    {
        return m / n;
    }

    void show()
    {
        cout << m << "/" << n << endl;
    }
};

int main()
{
    Fraction f(10, 3);
    f.show();

    int x = f; // вызов оператора преобразования
    cout << "int: " << x << endl;

    cout << "Явно: " << (int)f << endl;

    return 0;
}
*/

/*
6_1
#include <iostream>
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
    Square(double side)
    {
        this->side = side;
    }

    double Area() override
    {
        return side * side;
    }

    double Perimeter() override
    {
        return 4 * side;
    }
};

class Rectangle : public Shape
{
private:
    double width, height;
public:
    Rectangle(double w, double h)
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

class Circle : public Shape
{
private:
    double radius;
public:
    Circle(double r)
    {
        radius = r;
    }

    double Area() override
    {
        return 3.14159 * radius * radius;
    }

    double Perimeter() override
    {
        return 2 * 3.14159 * radius;
    }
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

6_2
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

6_3
#include <iostream>
#include <string>
using namespace std;

class Human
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

    virtual string Info()
    {
        return "Человек: " + name + ", возраст: " + to_string(age);
    }

    virtual ~Human() {}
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
    Human* people[3];
    people[0] = new Human("Иван", 30);
    people[1] = new Student("Алексей", 20, "2 курс");
    people[2] = new Teacher("Мария", 45, "доцент");

    for (int i = 0; i < 3; i++)
        cout << people[i]->Info() << endl;

    for (int i = 0; i < 3; i++)
        delete people[i];

    return 0;
}

6_4
#include <iostream>
#include <string>
using namespace std;

class Car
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

    virtual string Info()
    {
        return "Машина: " + brand + ", год: " + to_string(year) +
               ", цвет: " + color;
    }

    virtual ~Car() {}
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
    Car* cars[3];
    cars[0] = new Sedan("Toyota", 2020, "синий", 500);
    cars[1] = new Truck("Volvo", 2018, "белый", 15000);
    cars[2] = new SportsCar("Ferrari", 2022, "красный", 320);

    for (int i = 0; i < 3; i++)
        cout << cars[i]->Info() << endl;

    for (int i = 0; i < 3; i++)
        delete cars[i];

    return 0;
}

6a_1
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

6a_2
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

6a_3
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

6a_4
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
*/