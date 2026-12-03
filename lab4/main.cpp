/**
 * @file main.cpp
 * @brief Тестовая программа для иерархии сотрудников.
 * @details Загружает объекты Manager, Developer и TeamLead из файла.
 * Employee и SalariedEmployee абстрактны, поэтому их объекты нельзя создать отдельно.
 */
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include "TeamLead.h"

using namespace std;

/**
 * @brief Загружает десять сотрудников из файла и проверяет иерархию классов.
 * @return 0 при успешном выполнении проверок, 1 при ошибке
 */
int main() {
    cout << "=== Тестирование иерархии сотрудников ===\n\n";


    ifstream file("employees.txt");
    if (!file.is_open()) {
        cerr << "Не удалось открыть employees.txt\n";
        return 1;
    }

    const int expectedCount = 10;
    Employee* employees[expectedCount]{};
    int loadedCount = 0;
    int exitCode = 0;

    try {
        string type, name;
        double baseSalary;
        int experience, roleCount;

        while (file >> type) {
            if (loadedCount == expectedCount) {
                throw runtime_error("В файле больше десяти записей");
            }

            if (!(file >> name >> baseSalary >> experience >> roleCount) ||
                baseSalary < 0.0 || experience < 0 || roleCount < 0) {
                throw runtime_error("Некорректные данные сотрудника типа " + type);
            }

            if (type == "Manager") {
                employees[loadedCount] = new Manager(name, baseSalary, experience, roleCount);
            } else if (type == "Developer") {
                employees[loadedCount] = new Developer(name, baseSalary, experience, roleCount);
            } else if (type == "TeamLead") {
                int projectCount;
                if (!(file >> projectCount) || projectCount < 0) {
                    throw runtime_error("Некорректное число проектов тимлида " + name);
                }

                employees[loadedCount] = new TeamLead(name, baseSalary, experience, roleCount, projectCount);
            } else {
                throw runtime_error("Неизвестный тип сотрудника: " + type);
            }

            ++loadedCount;
        }

        if (file.bad() || loadedCount != expectedCount) {
            throw runtime_error("Не удалось прочитать десять сотрудников");
        }

        file.close();
        cout << "Загружено сотрудников: " << loadedCount << '\n';


        cout << "\n--- 1. Полиморфный вывод ---\n";
        for (int i = 0; i < loadedCount; ++i) {
            Employee* employee = employees[i];
            cout << employee->getInfo() << ", зарплата: " << employee->calculateSalary() << '\n';
        }


        cout << "\n--- 2. Статистика ---\n";
        cout << "Живых сотрудников: " << Employee::getEmployeeCount() << '\n';
        cout << "Средняя зарплата: "<< Employee::getAverageSalary(employees, loadedCount) << '\n';


        cout << "\n--- 3. Копирование и присваивание ---\n";

        TeamLead* original = nullptr;
        for (int i = 0; i < loadedCount; ++i) {
            original = dynamic_cast<TeamLead*>(employees[i]);
            if (original != nullptr) {
                break;
            }
        }

        if (original == nullptr) {
            throw runtime_error("В файле нет тимлида для проверки копирования");
        }

        const string originalInfo = original->getInfo();

        TeamLead copy(*original);
        TeamLead assigned("Временный", 0.0, 0, 0, 0);
        assigned = *original;

        if (copy.getInfo() != originalInfo || assigned.getInfo() != originalInfo) {
            throw runtime_error("Данные тимлида скопировались неверно");
        }

        renameEmployee(copy, "Копия");
        renameEmployee(assigned, "После присваивания");

        if (original->getInfo() != originalInfo) {
            throw runtime_error("Изменились данные оригинала");
        }

        cout << "Оригинал: " << original->getInfo() << '\n';
        cout << "Копия: " << copy.getInfo() << '\n';
        cout << "После присваивания: " << assigned.getInfo() << '\n';


        cout << "\n--- 4. Множественное наследование ---\n";

        Manager* managerRole = original;
        Developer* developerRole = original;

        cout << "Как менеджер, подчинённых: "
             << managerRole->getSubordinateCount() << '\n';
        cout << "Как разработчик, проектов: "
             << developerRole->getProjectCount() << '\n';

        Employee* fromManager = managerRole;
        Employee* fromDeveloper = developerRole;

        if (fromManager != fromDeveloper) {
            throw runtime_error("У тимлида разные базовые части Employee");
        }

        cout << "Обе роли ведут к одному сотруднику: "
             << fromManager->getName() << '\n';
        cout << "Зарплата тимлида через Employee*: "
             << fromManager->calculateSalary() << '\n';
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        exitCode = 1;
    }


    for (int i = 0; i < loadedCount; ++i) {
        delete employees[i];
    }
    const int remaining = Employee::getEmployeeCount();
    cout << "\nСотрудников после удаления: " << remaining << '\n';

    if (remaining != 0) {
        cerr << "Счётчик сотрудников не вернулся к нулю\n";
        exitCode = 1;
    }

    return exitCode;
}
