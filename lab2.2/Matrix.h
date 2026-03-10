
#pragma once
#include <iostream>
#include <string>

using namespace std;

class Matrix
{
private:
    int** data;
    int rows;
    int cols;

    // Допоміжні закриті методи для роботи з пам'яттю
    void AllocateMemory();
    void FreeMemory();

public:
    // Конструктори та деструктор
    Matrix();                           // За умовчанням
    Matrix(int n);                      // З одним параметром (квадратна матриця n x n)
    Matrix(int r, int c);               // З двома параметрами (r рядків, c стовпців)
    Matrix(const Matrix& other);        // Конструктор копіювання
    ~Matrix();                          // Деструктор

    // Методи доступу (геттери - константні)
    int GetRows() const { return rows; }
    int GetCols() const { return cols; }
    int GetElement(int i, int j) const;

    // Методи запису (сеттери - з обов'язковою перевіркою)
    void SetElement(int i, int j, int value);
    void Resize(int r, int c); // Метод зміни розміру з перевіркою

    // Приведення типу (перетворення у літерний рядок)
    operator string() const;

    // Перевантаження операцій як МЕТОДІВ КЛАСУ
    Matrix& operator=(const Matrix& other);
    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(const Matrix& other);

    // Перевантаження операцій як ДРУЖНІХ ФУНКЦІЙ (бінарні операції)
    friend Matrix operator+(const Matrix& a, const Matrix& b);
    friend Matrix operator-(const Matrix& a, const Matrix& b);
    friend Matrix operator*(const Matrix& a, const Matrix& b);

    // Потокові операції введення-виведення
    friend ostream& operator<<(ostream& out, const Matrix& m);
    friend istream& operator>>(istream& in, Matrix& m);
};