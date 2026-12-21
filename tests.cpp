#include <gtest/gtest.h>
#include <stdexcept>
#include "calculator.h"

// Пример прямо из условия лабы
TEST(CalculatorBasic, LabExample) {
    EXPECT_DOUBLE_EQ(calculate("1.34+(2+4.56*(3-3))"), 3.34);
}

// Простые вычисления по одному действию
TEST(CalculatorBasic, SimpleOperations) {
    EXPECT_DOUBLE_EQ(calculate("2+3"), 5.0);
    EXPECT_DOUBLE_EQ(calculate("10-4"), 6.0);
    EXPECT_DOUBLE_EQ(calculate("3*7"), 21.0);
    EXPECT_DOUBLE_EQ(calculate("9/2"), 4.5);
}

// Проверяем приоритет операций, скобки и порядок вычитания/деления
TEST(CalculatorBasic, PrecedenceAndParentheses) {
    EXPECT_DOUBLE_EQ(calculate("2+3*4"), 14.0);
    EXPECT_DOUBLE_EQ(calculate("(2+3)*4"), 20.0);
    EXPECT_DOUBLE_EQ(calculate("((1+2)*(3+4))/7"), 3.0);
    EXPECT_DOUBLE_EQ(calculate("10-3-2"), 5.0);
    EXPECT_DOUBLE_EQ(calculate("24/6/2"), 2.0);
}

// Дробные числа и лишние пробелы
TEST(CalculatorBasic, FloatsAndSpaces) {
    EXPECT_DOUBLE_EQ(calculate("  1.5 + 2.5 * 4  "), 11.5);
    EXPECT_DOUBLE_EQ(calculate(".5 + 1.5"), 2.0);
}

// Деление на ноль (и явное, и когда ноль получается в скобках)
TEST(CalculatorErrors, DivisionByZero) {
    EXPECT_THROW(calculate("10/0"), std::runtime_error);
    EXPECT_THROW(calculate("5/(2-2)"), std::runtime_error);
}

// Ошибки со скобками
TEST(CalculatorErrors, ParenthesesErrors) {
    EXPECT_THROW(calculate("(1+2"), std::runtime_error);
    EXPECT_THROW(calculate("1+2)"), std::runtime_error);
    EXPECT_THROW(calculate("()"), std::runtime_error);
}

// Остальные ошибки ввода и синтаксиса
TEST(CalculatorErrors, SyntaxAndInputErrors) {
    EXPECT_THROW(calculate(""), std::runtime_error);
    EXPECT_THROW(calculate("   "), std::runtime_error);
    EXPECT_THROW(calculate("1+*2"), std::runtime_error);
    EXPECT_THROW(calculate("1 2 +"), std::runtime_error);
    EXPECT_THROW(calculate("2(3)"), std::runtime_error);
    EXPECT_THROW(calculate("1+"), std::runtime_error);
    EXPECT_THROW(calculate("1.2.3"), std::runtime_error);
    EXPECT_THROW(calculate("."), std::runtime_error);
    EXPECT_THROW(calculate("2+a"), std::runtime_error);
}
