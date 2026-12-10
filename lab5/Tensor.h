/**
 * @file Tensor.h
 * @brief Шаблон класса тензора фиксированного размера.
 */

#ifndef LAB5_TENSOR_H
#define LAB5_TENSOR_H

#include <cstddef>
#include <iostream>
#include <limits>
#include <type_traits>

using namespace std;

/// @brief Предварительное объявление шаблона класса Tensor.
template <typename T, int Rank, size_t Dim>
class Tensor;

/**
 * @brief Записывает элементы тензора в поток.
 * @tparam T Тип элементов тензора
 * @tparam Rank Ранг тензора
 * @tparam Dim Размерность тензора
 * @param output Поток вывода
 * @param tensor Тензор для вывода
 * @return Ссылка на поток вывода
 */
template <typename T, int Rank, size_t Dim>
ostream& operator<<(ostream& output, const Tensor<T, Rank, Dim>& tensor);

/**
 * @brief Считывает элементы тензора из потока.
 * @tparam T Тип элементов тензора
 * @tparam Rank Ранг тензора
 * @tparam Dim Размерность тензора
 * @param input Поток ввода
 * @param tensor Тензор для заполнения
 * @return Ссылка на поток ввода
 */
template <typename T, int Rank, size_t Dim>
istream& operator>>(istream& input, Tensor<T, Rank, Dim>& tensor);

/**
 * @brief Сворачивает тензор по первым двум осям.
 * @tparam T Тип элементов тензора
 * @tparam Rank Ранг исходного тензора
 * @tparam Dim Размерность тензора
 * @param tensor Исходный тензор
 * @pre Rank не меньше 2. Промежуточные суммы представимы в типе T.
 * @return След матрицы при Rank = 2 или тензор ранга Rank - 2
 */
template <typename T, int Rank, size_t Dim>
auto contract(const Tensor<T, Rank, Dim>& tensor);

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

private:
    /**
     * @brief Вычисляет количество элементов тензора.
     * @return Размерность Dim в степени Rank
     */
    static constexpr size_t elementCount();

    T data[elementCount()]{}; ///< Элементы тензора в одном массиве
    static size_t createdCount; ///< Число созданных объектов данного типа

    /// @brief Даёт оператору вывода доступ к элементам тензора.
    friend ostream& operator<< <T, Rank, Dim>(ostream& output, const Tensor& tensor);

    /// @brief Даёт оператору ввода доступ к элементам тензора.
    friend istream& operator>> <T, Rank, Dim>(istream& input, Tensor& tensor);

    /// @brief Даёт функции свёртки доступ к массивам исходного тензора и результата.
    template <typename U, int InputRank, size_t InputDim>
    friend auto contract(const Tensor<U, InputRank, InputDim>& tensor);

    /**
     * @brief Возвращает позицию, когда все индексы обработаны.
     * @param position Вычисленная позиция в массиве
     * @return Позиция элемента в массиве
     */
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
    /// @return Значение статического счётчика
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

/// @brief Начальное значение статического счётчика для данной инстанциации.
template <typename T, int Rank, size_t Dim>
size_t Tensor<T, Rank, Dim>::createdCount = 0;

/// @details Вычисляет размер массива последовательным умножением на Dim.
template <typename T, int Rank, size_t Dim>
constexpr size_t Tensor<T, Rank, Dim>::elementCount() {
    size_t count = 1;
    for (int i = 0; i < Rank; ++i) {
        count *= Dim;
    }
    return count;
}

/// @details Завершает рекурсию, когда осталась только вычисленная позиция.
template <typename T, int Rank, size_t Dim>
size_t Tensor<T, Rank, Dim>::linearIndex(size_t position) {
    return position;
}

/// @details Умножает накопленную позицию на Dim и прибавляет текущий индекс.
template <typename T, int Rank, size_t Dim>
template <typename... Rest>
size_t Tensor<T, Rank, Dim>::linearIndex(size_t position, size_t index, Rest... rest) {
    return linearIndex(position * Dim + index, rest...);
}

/// @details Учитывает создание объекта. Массив обнуляется при инициализации поля.
template <typename T, int Rank, size_t Dim>
Tensor<T, Rank, Dim>::Tensor() {
    ++createdCount;
}

/// @details Копирует подряд все элементы массива. Вызов конструктора по умолчанию учитывает копию в счётчике.
template <typename T, int Rank, size_t Dim>
Tensor<T, Rank, Dim>::Tensor(const Tensor& other) : Tensor() {
    for (size_t i = 0; i < elementCount(); ++i) {
        data[i] = other.data[i];
    }
}

/// @details Читает статическое поле createdCount.
template <typename T, int Rank, size_t Dim>
size_t Tensor<T, Rank, Dim>::getCreatedCount() {
    return createdCount;
}

/// @details Проверяет количество индексов при компиляции. Рекурсивно переводит набор индексов в позицию в массиве.
template <typename T, int Rank, size_t Dim>
template <typename... Indices>
T& Tensor<T, Rank, Dim>::operator()(Indices... indices) {
    static_assert(sizeof...(Indices) == Rank,
                  "Количество индексов должно совпадать с рангом тензора");
    return data[linearIndex(0, indices...)];
}

/// @details Рекурсивно переводит набор индексов в позицию в массиве. Возвращает константную ссылку.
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

private:
    T data[Dim]{}; ///< Элементы вектора
    static size_t createdCount; ///< Число созданных векторов данного типа

    /// @brief Даёт оператору вывода доступ к элементам тензора.
    friend ostream& operator<< <T, 1, Dim>(ostream& output, const Tensor& tensor);

    /// @brief Даёт оператору ввода доступ к элементам тензора.
    friend istream& operator>> <T, 1, Dim>(istream& input, Tensor& tensor);

    /// @brief Даёт функции свёртки доступ к массивам исходного тензора и результата.
    template <typename U, int InputRank, size_t InputDim>
    friend auto contract(const Tensor<U, InputRank, InputDim>& tensor);

public:
    /// @brief Создаёт вектор с нулевыми элементами.
    Tensor();

    /**
     * @brief Создаёт копию вектора.
     * @param other Вектор, чьи элементы копируем
     */
    Tensor(const Tensor& other);

    /// @brief Возвращает число созданных векторов данного типа.
    /// @return Значение статического счётчика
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

/// @brief Начальное значение статического счётчика для данной инстанциации.
template <typename T, size_t Dim>
size_t Tensor<T, 1, Dim>::createdCount = 0;

/// @details Учитывает создание объекта. Массив обнуляется при инициализации поля.
template <typename T, size_t Dim>
Tensor<T, 1, Dim>::Tensor() {
    ++createdCount;
}

/// @details Копирует Dim элементов массива. Вызов конструктора по умолчанию учитывает копию в счётчике.
template <typename T, size_t Dim>
Tensor<T, 1, Dim>::Tensor(const Tensor& other) : Tensor() {
    for (size_t i = 0; i < Dim; ++i) {
        data[i] = other.data[i];
    }
}

/// @details Читает статическое поле createdCount.
template <typename T, size_t Dim>
size_t Tensor<T, 1, Dim>::getCreatedCount() {
    return createdCount;
}

/// @details Использует индекс как позицию в массиве.
template <typename T, size_t Dim>
T& Tensor<T, 1, Dim>::operator()(size_t index) {
    return data[index];
}

/// @details Использует индекс как позицию в массиве. Возвращает константную ссылку.
template <typename T, size_t Dim>
const T& Tensor<T, 1, Dim>::operator()(size_t index) const {
    return data[index];
}

/**
 * @brief Частичная специализация тензора ранга 2.
 * @tparam T Тип элементов матрицы
 * @tparam Dim Количество строк и столбцов матрицы
 */
template <typename T, size_t Dim>
class Tensor<T, 2, Dim> {
    static_assert(is_arithmetic_v<T>, "Тип элементов должен быть арифметическим");
    static_assert(Dim > 0, "Размерность тензора должна быть больше 0");

private:
    T data[Dim * Dim]{}; ///< Элементы матрицы по строкам
    static size_t createdCount; ///< Число созданных матриц данного типа

    /// @brief Даёт оператору вывода доступ к элементам тензора.
    friend ostream& operator<< <T, 2, Dim>(ostream& output, const Tensor& tensor);

    /// @brief Даёт оператору ввода доступ к элементам тензора.
    friend istream& operator>> <T, 2, Dim>(istream& input, Tensor& tensor);

    /// @brief Даёт функции свёртки доступ к массивам исходного тензора и результата.
    template <typename U, int InputRank, size_t InputDim>
    friend auto contract(const Tensor<U, InputRank, InputDim>& tensor);

public:
    /// @brief Создаёт матрицу с нулевыми элементами.
    Tensor();

    /**
     * @brief Создаёт копию матрицы.
     * @param other Матрица, чьи элементы копируем
     */
    Tensor(const Tensor& other);

    /// @brief Возвращает число созданных матриц данного типа.
    /// @return Значение статического счётчика
    static size_t getCreatedCount();

    /**
     * @brief Возвращает ссылку на элемент матрицы.
     * @param row Индекс строки от 0 до Dim - 1
     * @param column Индекс столбца от 0 до Dim - 1
     * @return Ссылка на выбранный элемент
     */
    T& operator()(size_t row, size_t column);

    /**
     * @brief Читает элемент константной матрицы.
     * @param row Индекс строки от 0 до Dim - 1
     * @param column Индекс столбца от 0 до Dim - 1
     * @return Константная ссылка на выбранный элемент
     */
    const T& operator()(size_t row, size_t column) const;
};

/// @brief Начальное значение статического счётчика для данной инстанциации.
template <typename T, size_t Dim>
size_t Tensor<T, 2, Dim>::createdCount = 0;

/// @details Учитывает создание объекта. Массив обнуляется при инициализации поля.
template <typename T, size_t Dim>
Tensor<T, 2, Dim>::Tensor() {
    ++createdCount;
}

/// @details Копирует Dim * Dim элементов массива. Вызов конструктора по умолчанию учитывает копию в счётчике.
template <typename T, size_t Dim>
Tensor<T, 2, Dim>::Tensor(const Tensor& other) : Tensor() {
    for (size_t i = 0; i < Dim * Dim; ++i) {
        data[i] = other.data[i];
    }
}

/// @details Читает статическое поле createdCount.
template <typename T, size_t Dim>
size_t Tensor<T, 2, Dim>::getCreatedCount() {
    return createdCount;
}

/// @details Вычисляет позицию по формуле row * Dim + column.
template <typename T, size_t Dim>
T& Tensor<T, 2, Dim>::operator()(size_t row, size_t column) {
    return data[row * Dim + column];
}

/// @details Вычисляет позицию по формуле row * Dim + column. Возвращает константную ссылку.
template <typename T, size_t Dim>
const T& Tensor<T, 2, Dim>::operator()(size_t row, size_t column) const {
    return data[row * Dim + column];
}

/// @details Записывает элементы в порядке хранения, разделяя их пробелами.
template <typename T, int Rank, size_t Dim>
ostream& operator<<(ostream& output, const Tensor<T, Rank, Dim>& tensor) {
    constexpr size_t count = sizeof(tensor.data) / sizeof(T);
    output << +tensor.data[0];
    for (size_t i = 1; i < count; ++i) {
        output << ' ' << +tensor.data[i];
    }
    return output;
}

/// @details Сначала считывает значения во временный массив, затем заполняет тензор.
template <typename T, int Rank, size_t Dim>
istream& operator>>(istream& input, Tensor<T, Rank, Dim>& tensor) {
    constexpr size_t count = sizeof(tensor.data) / sizeof(T);
    using Value = decltype(+T{});
    T values[count]{};

    for (T& element : values) {
        Value value{};
        if (!(input >> value)) {
            return input;
        }

        if constexpr (!is_same_v<T, Value>) {
            if (value < numeric_limits<T>::lowest() || value > numeric_limits<T>::max()) {
                input.setstate(ios::failbit);
                return input;
            }
        }

        element = static_cast<T>(value);
    }

    for (size_t i = 0; i < count; ++i) {
        tensor.data[i] = values[i];
    }
    return input;
}

/**
 * @brief Выводит матрицу double размером 2 × 2 в две строки.
 * @param output Поток вывода
 * @param tensor Матрица для вывода
 * @return Ссылка на поток вывода
 */
template <>
inline ostream& operator<< <double, 2, 2>(ostream& output, const Tensor<double, 2, 2>& tensor) {
    output << tensor(0, 0) << ' ' << tensor(0, 1) << '\n';
    return output << tensor(1, 0) << ' ' << tensor(1, 1);
}

/// @details Суммирует элементы с равными индексами на первых двух осях.
template <typename T, int Rank, size_t Dim>
auto contract(const Tensor<T, Rank, Dim>& tensor) {
    static_assert(Rank >= 2, "Для свёртки нужны как минимум две оси");

    if constexpr (Rank == 2) {
        T sum{};
        for (size_t i = 0; i < Dim; ++i) {
            sum += tensor(i, i);
        }
        return sum;
    } else if constexpr (Rank > 2) {
        Tensor<T, Rank - 2, Dim> result;
        constexpr size_t blockSize = sizeof(result.data) / sizeof(T);

        for (size_t i = 0; i < Dim; ++i) {
            const size_t start = (i * Dim + i) * blockSize;
            for (size_t position = 0; position < blockSize; ++position) {
                result.data[position] += tensor.data[start + position];
            }
        }

        return result;
    }
}

#endif // LAB5_TENSOR_H
