#include "calculator.h"
#include <stack>
#include <stdexcept>
#include <cmath>

using namespace std;

// Чем больше число, тем выше приоритет операции
static int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Достаём два числа и знак из стеков, считаем и кладём результат обратно
static void applyOp(stack<double>& nums, stack<char>& ops) {
    if (nums.size() < 2) {
        throw runtime_error("Ошибка: недостаточно чисел для операции");
    }

    // Первым из стека выходит правый операнд, вторым — левый
    double b = nums.top(); nums.pop();
    double a = nums.top(); nums.pop();
    char op = ops.top(); ops.pop();

    if (op == '+') nums.push(a + b);
    else if (op == '-') nums.push(a - b);
    else if (op == '*') nums.push(a * b);
    else if (op == '/') {
        // Для double сравниваем с маленьким порогом, а не просто с 0
        if (abs(b) < 1e-12) {
            throw runtime_error("Ошибка: деление на ноль");
        }
        nums.push(a / b);
    }
}

double calculate(const string& expr) {
    stack<double> nums; // сюда складываем числа
    stack<char> ops;    // а сюда операции и скобки

    // Подсказывает, что сейчас ждём: число/'(' или оператор/')'
    // Помогает сразу ловить кривые записи вроде "1 2 +" или "1 + * 2"
    bool expectNumber = true;

    for (size_t i = 0; i < expr.size(); ) {
        char c = expr[i];

        // Пробелы и табы просто пропускаем
        if (c == ' ' || c == '\t') {
            i++;
            continue;
        }

        // Если встретили цифру или точку — собираем всё число целиком
        if ((c >= '0' && c <= '9') || c == '.') {
            if (!expectNumber) {
                throw runtime_error("Ошибка: ожидался оператор");
            }

            string numStr;
            bool hasDot = false;

            while (i < expr.size() && ((expr[i] >= '0' && expr[i] <= '9') || expr[i] == '.')) {
                if (expr[i] == '.') {
                    if (hasDot) throw runtime_error("Ошибка: лишняя точка в числе");
                    hasDot = true;
                }
                numStr += expr[i++];
            }

            // Одинокая точка без цифр — это не число
            if (numStr == ".") {
                throw runtime_error("Ошибка: некорректное число");
            }

            nums.push(stod(numStr));
            expectNumber = false;
            continue;
        }

        if (c == '(') {
            if (!expectNumber) {
                throw runtime_error("Ошибка: ожидался оператор перед '('");
            }
            ops.push(c);
            expectNumber = true;
            i++;
        } else if (c == ')') {
            if (expectNumber) {
                throw runtime_error("Ошибка: пустые скобки или пропущено число");
            }
            // Считаем всё, что накопилось внутри скобок, пока не дойдём до '('
            while (!ops.empty() && ops.top() != '(') {
                applyOp(nums, ops);
            }
            if (ops.empty()) {
                throw runtime_error("Ошибка: лишняя закрывающая скобка");
            }
            ops.pop(); // выкидываем саму '('
            expectNumber = false;
            i++;
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (expectNumber) {
                throw runtime_error("Ошибка: пропущено число перед оператором");
            }
            // Если предыдущая операция не слабее текущей, сначала выполняем её
            while (!ops.empty() && priority(ops.top()) >= priority(c)) {
                applyOp(nums, ops);
            }
            ops.push(c);
            expectNumber = true;
            i++;
        } else {
            throw runtime_error(string("Ошибка: неизвестный символ '") + c + "'");
        }
    }

    if (nums.empty()) {
        throw runtime_error("Ошибка: пустое выражение");
    }
    if (expectNumber) {
        throw runtime_error("Ошибка: выражение не закончено");
    }

    // Досчитываем оставшиеся в стеке операции
    while (!ops.empty()) {
        if (ops.top() == '(') {
            throw runtime_error("Ошибка: незакрытая скобка");
        }
        applyOp(nums, ops);
    }

    return nums.top();
}
