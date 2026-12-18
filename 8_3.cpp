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
    string tests[] = { "123", "-45", "12a3", "", "-" };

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