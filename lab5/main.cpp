/**
 * @file main.cpp
 * @brief Загружает тензоры из файла и проверяет работу шаблона.
 */

#include <fstream>
#include <iostream>
#include <sstream>

#include "Tensor.h"

using namespace std;

/**
 * @brief Загружает десять тензоров и выполняет проверки.
 * @details Проверяет доступ по индексам, счётчик объектов, свёртку и вывод матрицы.
 * @return 0 при успехе, 1 при ошибке загрузки или проверки
 */
int main() {
    using TestTensor = Tensor<int, 3, 2>;
    constexpr size_t tensorCount = 10;

    ifstream input("tensors.txt");
    if (!input) {
        cerr << "Не удалось открыть tensors.txt\n";
        return 1;
    }

    TestTensor tensors[tensorCount];
    for (size_t i = 0; i < tensorCount; ++i) {
        if (!(input >> tensors[i])) {
            cerr << "Не удалось прочитать тензор №" << i + 1 << '\n';
            return 1;
        }
    }

    const TestTensor& first = tensors[0];
    if (first(1, 0, 1) != 6 || TestTensor::getCreatedCount() != tensorCount) {
        cerr << "Ошибка проверки доступа к элементам или счётчика\n";
        return 1;
    }

    const auto vector = contract(first);
    if (vector(0) != 8 || vector(1) != 10) {
        cerr << "Ошибка проверки свёртки тензора ранга 3\n";
        return 1;
    }

    Tensor<double, 2, 2> matrix;
    matrix(0, 0) = 1;
    matrix(0, 1) = 2;
    matrix(1, 0) = 3;
    matrix(1, 1) = 4;

    ostringstream matrixOutput;
    matrixOutput << matrix;
    if (contract(matrix) != 5 || matrixOutput.str() != "1 2\n3 4") {
        cerr << "Ошибка проверки свёртки или вывода матрицы\n";
        return 1;
    }

    cout << "Прочитано тензоров: " << tensorCount << '\n';
    for (size_t i = 0; i < tensorCount; ++i) {
        cout << "Тензор №" << i + 1 << ": " << tensors[i] << '\n';
    }

    cout << "\nЭлемент (1, 0, 1) первого тензора: " << first(1, 0, 1) << '\n';
    cout << "Создано тензоров Tensor<int, 3, 2>: " << TestTensor::getCreatedCount() << '\n';
    cout << "Свёртка первого тензора: " << vector << '\n';
    cout << "Матрица 2 × 2:\n" << matrixOutput.str() << '\n';
    cout << "Свёртка матрицы: " << contract(matrix) << '\n';
    cout << "Все проверки пройдены.\n";

    return 0;
}
