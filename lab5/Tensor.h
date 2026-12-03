#ifndef LAB5_TENSOR_H
#define LAB5_TENSOR_H

#include <cstddef>
#include <type_traits>

using namespace std;

/**
 * @class Tensor
 * @brief Тензор с рангом и размерностью, заданными при компиляции.
 * @tparam T Тип элементов тензора
 * @tparam Rank Количество индексов для доступа к элементу
 * @tparam Dim Количество допустимых значений каждого индекса
 */
template <typename T, int Rank, size_t Dim>
class Tensor {
    static_assert(is_arithmetic_v<T>, "T must be arithmetic");
    static_assert(Rank >= 1, "Rank must be at least 1");
    static_assert(Dim > 0, "Dim must be greater than 0");
};

#endif // LAB5_TENSOR_H