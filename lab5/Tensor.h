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
    static_assert(is_arithmetic_v<T>, "Тип элементов должен быть арифметическим");
    static_assert(Rank >= 1, "Ранг тензора должен быть не меньше 1");
    static_assert(Dim > 0, "Размерность тензора должна быть больше 0");

    /**
     * @brief Вычисляет количество элементов тензора.
     * @return Размерность Dim в степени Rank
     */
    static constexpr size_t elementCount();

    T data[elementCount()]{}; ///< Элементы тензора в одном массиве

    /// @brief Возвращает позицию, когда все индексы обработаны.
    static size_t linearIndex(size_t position);

    /**
     * @brief Добавляет один индекс к позиции и обрабатывает оставшиеся.
     * @tparam Rest Типы оставшихся индексов
     * @param position Позиция после обработки предыдущих индексов
     * @param index Текущий индекс
     * @param rest Оставшиеся индексы
     * @return Позиция элемента в массиве
     */
    template <typename... Rest>
    static size_t linearIndex(size_t position, size_t index, Rest... rest);

public:
    /**
     * @brief Возвращает ссылку на элемент по его индексам.
     * @tparam Indices Типы индексов
     * @param indices Индексы элемента
     * @pre Каждый индекс — целое число от 0 до Dim - 1.
     * @return Ссылка на выбранный элемент
     */
    template <typename... Indices>
    T& operator()(Indices... indices);
};

#include "Tensor.cpp"

#endif // LAB5_TENSOR_H