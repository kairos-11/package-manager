//
// Created by kairos on 10/11/25.
//

#ifndef LAB2_MYVECTOR_H
#define LAB2_MYVECTOR_H
#include <algorithm>
#include <stdexcept>

/**
 * @brief Шаблонный класс собственной реализации вектора.
 *
 * Класс предоставляет функциональность, аналогичную std::vector,
 * включая динамическое изменение размера, управление памятью
 * и итераторы для обхода элементов.
 *
 * @tparam T - тип данных элементов вектора.
 */
template<typename T>
class MyVector {
private:
    T* data;                ///< Указатель на массив данных типа T.
    size_t _size;           ///< Текущее количество элементов в векторе.
    size_t _capacity;       ///< Текущая вместимость вектора (выделенная память).

    /**
     * @brief Метод выделения памяти.
     * @param new_capacity Новая вместимость вектора.
     */
    void allocate(const size_t new_capacity) {
        if (new_capacity == 0) {
            data = nullptr;
            _capacity = 0;
            return;
        }
        data = static_cast<T*>(operator new[](new_capacity * sizeof(T)));
        _capacity = new_capacity;
    }

    /// Метод освобождения памяти.
    void deallocate() {
        if (data != nullptr) {
            for (size_t i = 0; i < _size; i++) {
                data[i].~T();
            }
            operator delete[](data);
            data = nullptr;
        }
        _size = 0;
        _capacity = 0;
    }

    /// Метод увеличения вместимости вектора.
    void grow() {
        const size_t new_capacity = _capacity == 0 ? 1 : _capacity * 2;
        reserve(new_capacity);
    }

    /// Метод уменьшения вместимости вектора.
    void shrink() {
        const size_t new_capacity = _size;
        T* new_data = static_cast<T*>(operator new[](new_capacity * sizeof(T)));

        for (size_t i = 0; i < _size; i++) {
            new (&new_data[i]) T(std::move_if_noexcept(data[i]));
            data[i].~T();
        }

        operator delete[](data);
        data = new_data;
        _capacity = new_capacity;
    }

public:
    /**
     * @brief Конструктор по умолчанию.
     *
     * Создает пустой вектор с нулевым размером и вместимостью.
     */
    MyVector(): data(nullptr), _size(0), _capacity(0) {}

    /**
     * @brief Инициализирующий конструктор по вместимости.
     * @param capacity Вместимость вектора.
     */
    explicit MyVector(const size_t capacity) : data(nullptr), _size(0), _capacity(capacity) {
        allocate(capacity);
    }

    /**
     * @brief Копирующий конструктор.
     * @param other Объект MyVector, откуда производится копирование.
     */
    MyVector(const MyVector& other) {
        allocate(other._capacity);
        _size = other._size;
        _capacity = other._capacity;
        for (size_t i = 0; i < _size; i++) {
            new (&data[i]) T(other.data[i]);
        }
    }

    /**
     * @brief Перемещающий конструктор.
     * @param other Ссылка rvalue на объект MyVector, откуда производится перемещение информации.
     */
    MyVector(MyVector&& other) noexcept:
        data(other.data), _size(other._size), _capacity(other._capacity) {
        other.data = nullptr;
        other._size = 0;
        other._capacity = 0;
    }

    /**
     * @brief Копирующий оператор присваивания.
     * @param other Ссылка на объект MyVector, откуда производится копирование информации.
     * @return Ссылка на измененный объект MyVector.
     */
    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            MyVector temp(other);
            swap(*this, temp);
        }
        return *this;
    }

    /**
     * @brief Перемещающий оператор присваивания.
     * @param other Ссылка rvalue на объект MyVector, откуда производится перемещение информации.
     * @return Ссылка на измененный объект MyVector.
     */
    MyVector& operator=(MyVector&& other) noexcept {
        if (this != &other) {
            deallocate();
            data = other.data;
            _size = other._size;
            _capacity = other._capacity;
            other._size = 0;
            other._capacity = 0;
            other.data = nullptr;
        }
        return *this;
    }

    /// Деструктор.
    ~MyVector() {
        deallocate();
    }

    /**
     * @brief Метод, резервирующий память для вектора.
     *
     * Увеличивает вместимость вектора до указанного значения.
     * Если new_capacity меньше текущей вместимости, генерируется исключение.
     *
     * @param new_capacity Новая вместимость вектора.
     * @throws std::invalid_argument Если метод вызван с целью уменьшения вместимости вектора.
     */
    void reserve(const size_t new_capacity) {
        if (new_capacity < _capacity) {
            throw std::invalid_argument("reserve cannot be used to decrease space");
        }
        T* new_data = static_cast<T*>(operator new[](new_capacity * sizeof(T)));

        for (size_t i = 0; i < _size; i++) {
            new (&new_data[i]) T(std::move_if_noexcept(data[i]));
            data[i].~T();
        }

        operator delete[](data);
        data = new_data;
        _capacity = new_capacity;
    }

    /**
     * @brief Добавляет элемент в конец вектора (копированием).
     * @param value Значение элемента для добавления.
     */
    void push_back(const T& value) {
        if (_size == _capacity) {
            grow();
        }
        new (&data[_size++]) T(value);
    }

    /**
     * @brief Добавляет элемент в конец вектора (перемещением).
     * @param value Значение элемента для добавления.
     */
    void push_back(T&& value) {
        if (_size == _capacity) {
            grow();
        }
        new (&data[_size++]) T(std::move(value));
    }

    /**
     * @brief Оператор доступа к элементу по индексу без проверки границ.
     * @param index Индекс элемента.
     * @return Ссылка на элемент по указанному индексу.
     */
    T& operator[](size_t index) {
        return data[index];
    }

    /**
     * @brief Константный оператор доступа к элементу по индексу без проверки границ.
     * @param index Индекс элемента.
     * @return Константная ссылка на элемент по указанному индексу.
     */
    const T& operator[](size_t index) const {
        return data[index];
    }

    /**
     * @brief Метод доступа к элементу по индексу с проверкой границ.
     * @param index Индекс элемента.
     * @return Константная ссылка на элемент по указанному индексу.
     * @throws std::out_of_range Если индекс выходит за границы вектора.
     */
    const T& at(size_t index) const {
        if (index >= _size)
            throw std::out_of_range("index out of range");
        return data[index];
    }

    /**
     * @brief Метод доступа к элементу по индексу с проверкой границ.
     * @param index Индекс элемента.
     * @return Ссылка на элемент по указанному индексу.
     * @throws std::out_of_range Если индекс выходит за границы вектора.
     */
    T& at(size_t index) {
        if (index >= _size)
            throw std::out_of_range("index out of range");
        return data[index];
    }

    /**
     * @brief Возвращает текущий размер вектора.
     * @return Количество элементов в векторе.
     */
    [[nodiscard]] size_t size() const { return _size; }

    /**
     * @brief Возвращает текущую вместимость вектора.
     * @return Вместимость вектора (количество элементов, которое может хранить без перераспределения памяти).
     */
    [[nodiscard]] size_t capacity() const { return _capacity; }

    /**
     * @brief Проверяет, пуст ли вектор.
     * @return True если вектор пуст, false в противном случае.
     */
    bool empty() const { return _size == 0; }

    /**
     * @brief Удаляет последний элемент вектора.
     * @throws std::out_of_range Если вектор пуст.
     */
    void pop_back() {
        if (_size <= 0) {
            throw std::out_of_range("size out of range");
        }
        data[_size--].~T();
    }

    /**
     * @brief Очищает вектор, удаляя все элементы.
     */
    void clear() {
        deallocate();
    }

    /**
     * @brief Обменивает содержимое двух векторов.
     * @param first Первый вектор.
     * @param second Второй вектор.
     */
    friend void swap(MyVector& first, MyVector& second) noexcept {
        using std::swap;
        swap(first._size, second._size);
        swap(first._capacity, second._capacity);
        swap(first.data, second.data);
    }

    /**
     * @brief Возвращает итератор на начало вектора.
     * @return Указатель на первый элемент вектора.
     */
    T* begin() { return &data[0]; }

    /**
     * @brief Возвращает итератор на конец вектора (элемент после последнего).
     * @return Указатель на элемент, следующий за последним элементом вектора.
     */
    T* end() { return &data[_size]; }

    /**
     * @brief Возвращает константный итератор на начало вектора.
     * @return Константный указатель на первый элемент вектора.
     */
    const T* begin() const { return &data[0]; }

    /**
     * @brief Возвращает константный итератор на конец вектора.
     * @return Константный указатель на элемент, следующий за последним элементом вектора.
     */
    const T* end() const { return &data[_size]; }

    /**
     * @brief Удаляет элемент в указанной позиции.
     * @param pos Итератор на удаляемый элемент.
     * @return Итератор на элемент, следующий за удаленным.
     * @throws std::out_of_range Если итератор выходит за границы вектора.
     */
    T* erase(T* pos) {
        if (pos < data || pos >= end()) {
            throw std::out_of_range("iterator out of range");
        }

        pos->~T();

        for (T* it = pos; it < end() - 1; ++it) {
            new (it) T(std::move_if_noexcept(*(it+1)));
            (it + 1)->~T();
        }

        --_size;
        return pos;
    }

    /**
     * @brief Удаляет диапазон элементов [first, last).
     * @param first Итератор на первый удаляемый элемент.
     * @param last Итератор на элемент после последнего удаляемого элемента.
     * @return Итератор на элемент, следующий за последним удаленным элементом.
     * @throws std::out_of_range Если итераторы выходят за границы вектора или first > last.
     */
    T* erase(T* first, T* last) {
        if (first > last || first < data || last > end()) {
            throw std::out_of_range("iterator out of range");
        }

        if (first == last) {
            return first;
        }

        const size_t n = std::distance(first, last);

        for (T* it = first; it < last; ++it) {
            it->~T();
        }

        T* src = last;
        T* dst = first;
        while (src != data + _size) {
            new (dst) T(std::move_if_noexcept(*src));
            src->~T();
            ++dst;
            ++src;
        }

        _size -= n;
        return first;
    }
};

#endif //LAB2_MYVECTOR_H