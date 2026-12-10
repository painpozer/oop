/**
* @file Tensor.cpp
 * @brief Реализация явной специализации оператора вывода.
 */

#include "Tensor.h"

/// @details Записывает строки матрицы через перевод строки.
template <>
ostream& operator<< <double, 2, 2>(ostream& output, const Tensor<double, 2, 2>& tensor) {
    output << tensor(0, 0) << ' ' << tensor(0, 1) << '\n';
    return output << tensor(1, 0) << ' ' << tensor(1, 1);
}
