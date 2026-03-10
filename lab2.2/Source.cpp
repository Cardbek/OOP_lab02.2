
#include <iostream>
#include "Matrix.h"
#include <Windows.h>

using namespace std;

// Структура для демонстрації розміру без вирівнювання
#pragma pack(push, 1)
class MatrixPacked {
    int** data;
    int rows;
    int cols;
};
#pragma pack(pop)

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Демонстрація конструкторів ===" << endl;
    Matrix m1;              // Конструктор за умовчанням
    Matrix m2(2);           // Конструктор з 1 параметром (2x2)
    Matrix m3(2, 3);        // Конструктор з 2 параметрами (2x3)

    // Ручне заповнення m3 через безпечний setter
    m3.SetElement(0, 0, 1); m3.SetElement(0, 1, 2); m3.SetElement(0, 2, 3);
    m3.SetElement(1, 0, 4); m3.SetElement(1, 1, 5); m3.SetElement(1, 2, 6);

    cout << "Матриця m3 (2x3):\n" << m3;

    Matrix m4 = m3;         // Конструктор копіювання
    cout << "Матриця m4 (копія m3):\n" << m4;

    cout << "\n=== Демонстрація масиву об'єктів ===" << endl;
    Matrix arr[3]; // Масив з 3-х порожніх матриць
    for (int i = 0; i < 3; i++) {
        arr[i].Resize(2, 2);
        arr[i].SetElement(0, 0, i + 1);
        arr[i].SetElement(1, 1, i + 1);
        cout << "arr[" << i << "]:\n" << arr[i];
    }

    cout << "\n=== Демонстрація введення/виведення та операцій ===" << endl;
    Matrix A, B;
    cout << "Створення матриці A:\n";
    cin >> A;
    cout << "Створення матриці B:\n";
    cin >> B;

    cout << "\nМатриця A:\n" << string(A);
    cout << "Матриця B:\n" << B; // Використання перевантаженого <<

    cout << "\n--- Арифметичні операції ---" << endl;
    Matrix C = A + B;
    cout << "A + B =\n" << C;

    C = A - B;
    cout << "A - B =\n" << C;

    Matrix D = A * B;
    cout << "A * B =\n" << D;

    cout << "\n--- Складене присвоєння ---" << endl;
    A += B;
    cout << "Після A += B, поточна A:\n" << A;

    A -= B;
    cout << "Після A -= B, поточна A:\n" << A;

    A *= B;
    cout << "Після A *= B, поточна A:\n" << A;

    cout << "\n=== Розміри класів в пам'яті ===" << endl;
    // Демонстрація різниці у вирівнюванні пам'яті компілятором
    cout << "Розмір класу Matrix (стандартне вирівнювання): " << sizeof(Matrix) << " байт" << endl;
    cout << "Розмір класу Matrix з #pragma pack(1): " << sizeof(MatrixPacked) << " байт" << endl;

    return 0;
}