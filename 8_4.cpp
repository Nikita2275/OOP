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