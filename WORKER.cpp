// WORKER.cpp — реализация методов класса работника организации «Синергия»
#include "WORKER.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

// --- конструктор по умолчанию ---
WORKER::WORKER() : name("Не указано"), post("Не указана"), salary(0.0), year(2026) {}

// --- конструктор с параметрами ---
WORKER::WORKER(std::string n, std::string p, double s, int y)
    : name(std::move(n)), post(std::move(p)), salary(s), year(y) {}

// --- конструктор копирования ---
WORKER::WORKER(const WORKER& other)
    : name(other.name), post(other.post), salary(other.salary), year(other.year) {}

// --- деструктор ---
WORKER::~WORKER() {}

// --- методы изменения полей ---
void WORKER::setName(const std::string& n) { name = n; }
void WORKER::setPost(const std::string& p) { post = p; }

void WORKER::setSalary(double s) {
    if (s >= 0) salary = s;
}

void WORKER::setYear(int y) {
    if (y >= 2005 && y <= 2026) year = y; // университет основан в 2005 году
}

// --- методы получения полей ---
std::string WORKER::getName()  const { return name; }
std::string WORKER::getPost()   const { return post; }
double WORKER::getSalary()     const { return salary; }
int WORKER::getYear()          const { return year; }

// --- стаж работы к указанному году ---
int WORKER::experience(int currentYear) const {
    return currentYear - year;
}

// --- превышает ли стаж введённое значение ---
bool WORKER::hasExperienceMoreThan(int currentYear, int minYears) const {
    return experience(currentYear) > minYears;
}

// --- отображение полей класса ---
void WORKER::show() const {
    std::cout << "| " << std::left << std::setw(28) << name
              << "| " << std::setw(30) << post
              << "| " << std::setw(12) << salary
              << "| " << std::setw(6) << year << "|\n";
}

// --- ввод полей с клавиатуры ---
void WORKER::input() {
    std::cout << "Фамилия и инициалы работника: ";
    std::getline(std::cin, name);

    std::cout << "Должность (например: Ректор, Проректор, Декан, Доцент, Преподаватель): ";
    std::getline(std::cin, post);

    while (true) {
        std::cout << "Зарплата, руб.: ";
        if (std::cin >> salary && salary >= 0) break;
        std::cout << "Ошибка: введите неотрицательное число!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    while (true) {
        std::cout << "Год поступления на работу (2005–2026): ";
        if (std::cin >> year && year >= 2005 && year <= 2026) break;
        std::cout << "Ошибка: год должен быть в диапазоне 2005–2026!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
