
#include "Matrix.h"
#include <sstream>
#include <iomanip>

using namespace std;

// --- Допоміжні методи ---
void Matrix::AllocateMemory()
{
    if (rows > 0 && cols > 0) {
        data = new int* [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new int[cols] {0}; // ініціалізуємо нулями
        }
    }
    else {
        data = nullptr;
    }
}

void Matrix::FreeMemory()
{
    if (data != nullptr) {
        for (int i = 0; i < rows; i++) {
            delete[] data[i];
        }
        delete[] data;
        data = nullptr;
    }
}

// --- Конструктори та деструктор ---
Matrix::Matrix() : rows(0), cols(0), data(nullptr) {}

Matrix::Matrix(int n)
{
    if (n <= 0) n = 1; // Контроль аргументів
    rows = n;
    cols = n;
    AllocateMemory();
}

Matrix::Matrix(int r, int c)
{
    if (r <= 0) r = 1; // Контроль аргументів
    if (c <= 0) c = 1;
    rows = r;
    cols = c;
    AllocateMemory();
}

Matrix::Matrix(const Matrix& other)
{
    rows = other.rows;
    cols = other.cols;
    AllocateMemory();
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            data[i][j] = other.data[i][j];
        }
    }
}

Matrix::~Matrix()
{
    FreeMemory();
}

// --- Методи доступу та запису ---
int Matrix::GetElement(int i, int j) const
{
    if (i >= 0 && i < rows && j >= 0 && j < cols) {
        return data[i][j];
    }
    cerr << "Помилка: індекс за межами матриці!" << endl;
    return 0;
}

void Matrix::SetElement(int i, int j, int value)
{
    // Неможливо обійти перевірку меж!
    if (i >= 0 && i < rows && j >= 0 && j < cols) {
        data[i][j] = value;
    }
    else {
        cerr << "Помилка: індекс за межами матриці! Значення не змінено." << endl;
    }
}

void Matrix::Resize(int r, int c)
{
    if (r > 0 && c > 0) {
        FreeMemory();
        rows = r;
        cols = c;
        AllocateMemory();
    }
    else {
        cerr << "Помилка: розміри матриці мають бути додатніми!" << endl;
    }
}

// --- Приведення типу ---
Matrix::operator string() const
{
    stringstream ss;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            ss << setw(5) << data[i][j] << " ";
        }
        ss << "\n";
    }
    return ss.str();
}

// --- Перевантаження операцій (Методи класу) ---
Matrix& Matrix::operator=(const Matrix& other)
{
    if (this != &other) { // Захист від самоприсвоєння
        FreeMemory();
        rows = other.rows;
        cols = other.cols;
        AllocateMemory();
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }
    return *this;
}

Matrix& Matrix::operator+=(const Matrix& other)
{
    if (rows == other.rows && cols == other.cols) {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] += other.data[i][j];
    }
    else {
        cerr << "Помилка +=: розміри матриць не співпадають!" << endl;
    }
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other)
{
    if (rows == other.rows && cols == other.cols) {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] -= other.data[i][j];
    }
    else {
        cerr << "Помилка -=: розміри матриць не співпадають!" << endl;
    }
    return *this;
}

Matrix& Matrix::operator*=(const Matrix& other)
{
    // Реалізуємо через створення тимчасової матриці, оскільки розміри можуть змінитись
    *this = *this * other;
    return *this;
}

// --- Перевантаження операцій (Дружні функції) ---
Matrix operator+(const Matrix& a, const Matrix& b)
{
    if (a.rows == b.rows && a.cols == b.cols) {
        Matrix res(a.rows, a.cols);
        for (int i = 0; i < a.rows; i++)
            for (int j = 0; j < a.cols; j++)
                res.data[i][j] = a.data[i][j] + b.data[i][j];
        return res;
    }
    cerr << "Помилка +: розміри матриць не співпадають!" << endl;
    return Matrix();
}

Matrix operator-(const Matrix& a, const Matrix& b)
{
    if (a.rows == b.rows && a.cols == b.cols) {
        Matrix res(a.rows, a.cols);
        for (int i = 0; i < a.rows; i++)
            for (int j = 0; j < a.cols; j++)
                res.data[i][j] = a.data[i][j] - b.data[i][j];
        return res;
    }
    cerr << "Помилка -: розміри матриць не співпадають!" << endl;
    return Matrix();
}

Matrix operator*(const Matrix& a, const Matrix& b)
{
    if (a.cols == b.rows) {
        Matrix res(a.rows, b.cols);
        for (int i = 0; i < a.rows; i++) {
            for (int j = 0; j < b.cols; j++) {
                res.data[i][j] = 0;
                for (int k = 0; k < a.cols; k++) {
                    res.data[i][j] += a.data[i][k] * b.data[k][j];
                }
            }
        }
        return res;
    }
    cerr << "Помилка *: кількість стовпців першої матриці не дорівнює кількості рядків другої!" << endl;
    return Matrix();
}

ostream& operator<<(ostream& out, const Matrix& m)
{
    out << string(m); // Використовуємо перевантажене приведення типу до string
    return out;
}

istream& operator>>(istream& in, Matrix& m)
{
    int r, c;
    cout << "Введіть кількість рядків: ";
    in >> r;
    cout << "Введіть кількість стовпців: ";
    in >> c;

    m.Resize(r, c); // Безпечно змінюємо розмір

    cout << "Введіть елементи матриці (" << r << "x" << c << "):" << endl;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cout << "Елемент [" << i << "][" << j << "]: ";
            in >> m.data[i][j];
        }
    }
    return in;
}