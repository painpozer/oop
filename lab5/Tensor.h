/**
 * @file Tensor.h
 * @brief Шаблон класса тензора фиксированного размера.
 */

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
    static size_t createdCount; ///< Число созданных объектов данного типа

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
    /// @brief Создаёт тензор с нулевыми элементами.
    Tensor();

    /**
     * @brief Создаёт копию тензора.
     * @param other Тензор, чьи элементы копируем
     */
    Tensor(const Tensor& other);

    /// @brief Возвращает число созданных объектов данного типа тензора.
    static size_t getCreatedCount();

    /**
     * @brief Возвращает ссылку на элемент по его индексам.
     * @tparam Indices Типы индексов
     * @param indices Индексы элемента
     * @pre Каждый индекс — целое число от 0 до Dim - 1.
     * @return Ссылка на выбранный элемент
     */
    template <typename... Indices>
    T& operator()(Indices... indices);

    /**
     * @brief Читает элемент константного тензора по индексам.
     * @tparam Indices Типы индексов
     * @param indices Индексы элемента
     * @pre Каждый индекс — целое число от 0 до Dim - 1.
     * @return Константная ссылка на выбранный элемент
     */
    template <typename... Indices>
    const T& operator()(Indices... indices) const;
};

template <typename T, int Rank, size_t Dim>
size_t Tensor<T, Rank, Dim>::createdCount = 0;

template <typename T, int Rank, size_t Dim>
constexpr size_t Tensor<T, Rank, Dim>::elementCount() {
    size_t count = 1;
    for (int i = 0; i < Rank; ++i) {
        count *= Dim;
    }
    return count;
}

template <typename T, int Rank, size_t Dim>
size_t Tensor<T, Rank, Dim>::linearIndex(size_t position) {
    return position;
}

template <typename T, int Rank, size_t Dim>
template <typename... Rest>
size_t Tensor<T, Rank, Dim>::linearIndex(size_t position, size_t index, Rest... rest) {
    return linearIndex(position * Dim + index, rest...);
}

template <typename T, int Rank, size_t Dim>
Tensor<T, Rank, Dim>::Tensor() {
    ++createdCount;
}

template <typename T, int Rank, size_t Dim>
Tensor<T, Rank, Dim>::Tensor(const Tensor& other) : Tensor() {
    for (size_t i = 0; i < elementCount(); ++i) {
        data[i] = other.data[i];
    }
}

template <typename T, int Rank, size_t Dim>
size_t Tensor<T, Rank, Dim>::getCreatedCount() {
    return createdCount;
}

template <typename T, int Rank, size_t Dim>
template <typename... Indices>
T& Tensor<T, Rank, Dim>::operator()(Indices... indices) {
    static_assert(sizeof...(Indices) == Rank,
                  "Количество индексов должно совпадать с рангом тензора");
    return data[linearIndex(0, indices...)];
}

template <typename T, int Rank, size_t Dim>
template <typename... Indices>
const T& Tensor<T, Rank, Dim>::operator()(Indices... indices) const {
    static_assert(sizeof...(Indices) == Rank,
                  "Количество индексов должно совпадать с рангом тензора");
    return data[linearIndex(0, indices...)];
}
/**
 * @brief Частичная специализация тензора ранга 1.
 * @tparam T Тип элементов вектора
 * @tparam Dim Количество элементов вектора
 */
template <typename T, size_t Dim>
class Tensor<T, 1, Dim> {
    static_assert(is_arithmetic_v<T>, "Тип элементов должен быть арифметическим");
    static_assert(Dim > 0, "Размерность тензора должна быть больше 0");

    T data[Dim]{}; ///< Элементы вектора
    static size_t createdCount; ///< Число созданных векторов данного типа

public:
    /// @brief Создаёт вектор с нулевыми элементами.
    Tensor();

    /**
     * @brief Создаёт копию вектора.
     * @param other Вектор, чьи элементы копируем
     */
    Tensor(const Tensor& other);

    /// @brief Возвращает число созданных векторов данного типа.
    static size_t getCreatedCount();

    /**
     * @brief Возвращает ссылку на элемент вектора.
     * @param index Индекс от 0 до Dim - 1
     * @return Ссылка на выбранный элемент
     */
    T& operator()(size_t index);

    /**
     * @brief Читает элемент константного вектора.
     * @param index Индекс от 0 до Dim - 1
     * @return Константная ссылка на выбранный элемент
     */
    const T& operator()(size_t index) const;
};

template <typename T, size_t Dim>
size_t Tensor<T, 1, Dim>::createdCount = 0;

template <typename T, size_t Dim>
Tensor<T, 1, Dim>::Tensor() {
    ++createdCount;
}

template <typename T, size_t Dim>
Tensor<T, 1, Dim>::Tensor(const Tensor& other) : Tensor() {
    for (size_t i = 0; i < Dim; ++i) {
        data[i] = other.data[i];
    }
}

template <typename T, size_t Dim>
size_t Tensor<T, 1, Dim>::getCreatedCount() {
    return createdCount;
}

template <typename T, size_t Dim>
T& Tensor<T, 1, Dim>::operator()(size_t index) {
    return data[index];
}

template <typename T, size_t Dim>
const T& Tensor<T, 1, Dim>::operator()(size_t index) const {
    return data[index];
}

#endif // LAB5_TENSOR_H