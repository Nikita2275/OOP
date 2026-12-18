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