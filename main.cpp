#include <iostream>
#include <string>
#include <stdexcept>
#include "calculator.h"

using namespace std;

int main() {
    string line;
    cout << "Введите выражение (или 'exit' для выхода):\n";

    // Читаем выражения построчно, пока пользователь не введёт exit
    while (cout << "> " && getline(cin, line)) {
        if (line == "exit") break;
        try {
            cout << "Результат: " << calculate(line) << "\n";
        } catch (const exception& e) {
            // Если выражение кривое — просто печатаем ошибку и работаем дальше
            cout << e.what() << "\n";
        }
    }

    return 0;
}
