// main.cpp — программа учёта сотрудников университета «Синергия»
#include "WORKER.h"

#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>

int main() {
    std::locale::global(std::locale(""));
    std::vector<WORKER> workers;  // динамический массив объектов класса
    int n;
    const int CURRENT_YEAR = 2026;

    std::cout << "=== Учёт сотрудников МФПУ «Синергия» ===\n";

    // --- ввод количества работников ---
    while (true) {
        std::cout << "Введите количество работников: ";
        if (std::cin >> n && n > 0) break;
        std::cout << "Ошибка: введите натуральное число!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // --- ввод данных работников с клавиатуры ---
    for (int i = 0; i < n; ++i) {
        std::cout << "\n--- Работник № " << i + 1 << " ---\n";
        WORKER w;
        w.input();
        workers.push_back(w);
    }

    // --- отображение всего списка ---
    std::cout << "\n=== Список сотрудников университета «Синергия» ===\n";
    std::cout << "+-----------------------------+--------------------------------+--------------+--------+\n";
    std::cout << "| " << std::left << std::setw(28) << "Фамилия и инициалы"
              << "| " << std::setw(30) << "Должность"
              << "| " << std::setw(12) << "Зарплата"
              << "| " << std::setw(6) << "Год" << "|\n";
    std::cout << "+-----------------------------+--------------------------------+--------------+--------+\n";
    for (const auto& w : workers) w.show();
    std::cout << "+-----------------------------+--------------------------------+--------------+--------+\n";

    // --- ввод стажа и поиск по заданию ---
    int minStazh;
    while (true) {
        std::cout << "\nВведите значение стажа для сравнения: ";
        if (std::cin >> minStazh && minStazh >= 0) break;
        std::cout << "Ошибка: введите неотрицательное число!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "\nРаботники, чей стаж превышает " << minStazh << " лет:\n";
    bool found = false;
    for (const auto& w : workers) {
        if (w.hasExperienceMoreThan(CURRENT_YEAR, minStazh)) {
            w.show();
            std::cout << "    (стаж: " << w.experience(CURRENT_YEAR) << " лет)\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "Работников со стажем более " << minStazh << " лет не найдено.\n";

    return 0;
}
