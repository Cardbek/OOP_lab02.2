#include "pch.h"
#include "CppUnitTest.h"
#include "../lab2.2/Matrix.h" 
#include "../lab2.2/Matrix.cpp" 
#include "../lab2.2/Source.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(MatrixTests)
    {
    public:

        TEST_METHOD(TestConstructorsAndAccessors)
        {
            // Тестуємо створення матриці 2x3
            Matrix m(2, 3);
            Assert::AreEqual(2, m.GetRows());
            Assert::AreEqual(3, m.GetCols());

            // Тестуємо запис та зчитування елемента
            m.SetElement(0, 0, 5);
            m.SetElement(1, 2, 10);

            Assert::AreEqual(5, m.GetElement(0, 0));
            Assert::AreEqual(10, m.GetElement(1, 2));

            // Перевіряємо, що інші елементи ініціалізовані нулями
            Assert::AreEqual(0, m.GetElement(0, 1));
        }

        TEST_METHOD(TestDeepCopy)
        {
            // Тестуємо конструктор копіювання на предмет "глибокого копіювання"
            Matrix m1(2, 2);
            m1.SetElement(0, 0, 100);

            Matrix m2 = m1; // Викликається конструктор копіювання
            m2.SetElement(0, 0, 200); // Змінюємо копію

            // Оригінал не повинен змінитися! Якщо змінився - у нас витік або мішанина вказівників
            Assert::AreEqual(100, m1.GetElement(0, 0));
            Assert::AreEqual(200, m2.GetElement(0, 0));
        }

        TEST_METHOD(TestAddition)
        {
            // Тестуємо оператор +
            Matrix m1(2, 2);
            m1.SetElement(0, 0, 1);
            m1.SetElement(1, 1, 2);

            Matrix m2(2, 2);
            m2.SetElement(0, 0, 3);
            m2.SetElement(1, 1, 4);

            Matrix result = m1 + m2;

            Assert::AreEqual(4, result.GetElement(0, 0)); // 1 + 3
            Assert::AreEqual(6, result.GetElement(1, 1)); // 2 + 4
            Assert::AreEqual(0, result.GetElement(0, 1)); // 0 + 0
        }

        TEST_METHOD(TestMultiplication)
        {
            // Тестуємо множення матриць (рядок на стовпець)
            // m1 (1x2): [1, 2]
            Matrix m1(1, 2);
            m1.SetElement(0, 0, 1);
            m1.SetElement(0, 1, 2);

            // m2 (2x1): [3]
            //           [4]
            Matrix m2(2, 1);
            m2.SetElement(0, 0, 3);
            m2.SetElement(1, 0, 4);

            // Результат має бути матрицею 1x1 зі значенням (1*3 + 2*4) = 11
            Matrix result = m1 * m2;

            Assert::AreEqual(1, result.GetRows());
            Assert::AreEqual(1, result.GetCols());
            Assert::AreEqual(11, result.GetElement(0, 0));
        }

        TEST_METHOD(TestCompoundAssignment)
        {
            // Тестуємо оператор +=
            Matrix m1(2, 2);
            m1.SetElement(0, 0, 5);

            Matrix m2(2, 2);
            m2.SetElement(0, 0, 3);

            m1 += m2; // m1 тепер має бути 8

            Assert::AreEqual(8, m1.GetElement(0, 0));
        }
    };
}