#pragma once

#include <cstddef>
#include <iterator>
#include <functional>
#include <stdexcept>
#include <utility>


/**
 * @class Table
 * @brief Шаблонный класс хеш-таблицы с цепочным разрешением коллизий
 * 
 * Реализует ассоциативный контейнер с ключами типа Key и значениями типа Value.
 * Поддерживает автоматическое рехеширование при превышении коэффициента нагрузки.
 * 
 * @tparam Key Тип ключа, должен поддерживать хеширование через std::hash<Key>
 * @tparam Value Тип значения
 */
template<typename Key, typename Value>
class Table {
private:
    /**
     * @struct Node
     * @brief Внутренняя структура узла цепочки коллизий
     */
    struct Node {
        std::pair<Key, Value> data; /**< Данные: пара ключ-значение */
        Node* next; /**< Указатель на следующий узел в цепочке */

        /**
         * @brief Конструктор узла
         * @param p Пара ключ-значение для инициализации узла
         */        
        explicit Node(const std::pair<Key, Value>& p)
            : data(p), next(nullptr) {}
    };

    Node** buckets; /**< Массив указателей на головы цепочек коллизий */
    size_t bucket_count; /**< Количество корзин (размер хеш-таблицы) */
    size_t element_count; /**< Количество элементов в таблице */

    static constexpr float LOAD_FACTOR_THRESHOLD = 0.75f; /**< Порог коэффициента нагрузки для рехеширования */
    static constexpr size_t INITIAL_CAP = 8; /**< Начальный размер таблицы */

    /**
     * @brief Вычислить хеш-индекс для ключа
     * @param key Ключ для хеширования
     * @return Индекс корзины в диапазоне [0, bucket_count)
     */
    size_t hash_key(const Key& key) const {
        return std::hash<Key>{}(key) % bucket_count;
    }

    /**
     * @brief Освободить память цепочки узлов
     * @param n Указатель на голову цепочки
     */
    void free_chain(Node* n) {
        while (n) {
            Node* tmp = n->next;
            delete n;
            n = tmp;
        }
    }

    /**
     * @brief Выполнить рехеширование таблицы
     * @param new_bucket_count Новый размер таблицы
     */
    void rehash(size_t new_bucket_count) {
        Node** new_buckets = new Node*[new_bucket_count]();
        for (size_t i = 0; i < bucket_count; i++) {
            Node* n = buckets[i];
            while (n) {
                Node* next = n->next;
                size_t idx = std::hash<Key>{}(n->data.first) % new_bucket_count;
                n->next = new_buckets[idx];
                new_buckets[idx] = n;
                n = next;
            }
        }
        delete[] buckets;
        buckets = new_buckets;
        bucket_count = new_bucket_count;
    }

    /**
     * @brief Проверить необходимость рехеширования и выполнить его при необходимости
     */
    void maybe_rehash() {
        if (element_count >= bucket_count * LOAD_FACTOR_THRESHOLD) {
            rehash(bucket_count * 2);
        }
    }

public:
    /**
     * @class Iterator
     * @brief Итератор для обхода элементов таблицы
     * 
     * Поддерживает категорию forward_iterator. Гарантирует обход всех элементов
     * таблицы в произвольном порядке (определяемом хеш-функцией).
     */
    class Iterator {
    private:
        Table* table; /**< Указатель на таблицу */
        size_t bucket; /**< Текущий индекс корзины */
        Node* node; /**< Текущий узел в цепочке */

        /**
         * @brief Перейти к следующей непустой корзине
         */
        void advance_bucket() {
            while (bucket < table->bucket_count && table->buckets[bucket] == nullptr)
                bucket++;
            node = (bucket < table->bucket_count) ? table->buckets[bucket] : nullptr;
        }

    public:
        using iterator_category = std::forward_iterator_tag; /**< Категория итератора */
        using value_type = std::pair<Key, Value>; /**< Тип значения */
        using pointer = value_type*; /**< Тип указателя */
        using reference = value_type&; /**< Тип ссылки */
        using difference_type = std::ptrdiff_t; /**< Тип разницы */

        /**
         * @brief Конструктор итератора
         * @param t Указатель на таблицу
         * @param b Начальный индекс корзины
         * @param n Начальный узел
         */
        Iterator(Table* t = nullptr, size_t b = 0, Node* n = nullptr)
            : table(t), bucket(b), node(n) {
            if (table && !node && bucket < table->bucket_count)
                advance_bucket();
        }

        /**
         * @brief оператор разыменовывания для получения ссылки на элемент
         * 
         * @return reference Ссылка на std::pair<Key, Value> текущего элемента
         */
        reference operator*() const { return node->data; }

        /**
         * @brief Оператор доступа к членам элемента
         * 
         * @return pointer Указатель на std::pair<Key, Value> текущего элемента
         */
        pointer operator->() const { return &node->data; }


        /**
         * @brief Оператор сравнения ==
         * 
         * @return bool Значение true если итераторы равны, false если не равны
         */
        bool operator==(const Iterator& rhs) const { return node == rhs.node; }
        /**
         * @brief Оператор сравнения !=
         * 
         * @return bool Значение false если итераторы равны, true если не равны
         */
        bool operator!=(const Iterator& rhs) const { return node != rhs.node; }

        /**
         * @brief Оператор инкремент
         * 
         * @return Iterator& Ссылка на следующий элемент.
         */
        Iterator& operator++() {
            if (!node) return *this;
            if (node->next)
                node = node->next;
            else {
                bucket++;
                advance_bucket();
            }
            return *this;
        }
    };

    /**
     * @class ConstIterator
     * @brief Константный итератор для обхода элементов таблицы
     */
    class ConstIterator {
        Iterator it; /**< Базовый итератор */

    public:
        /**
         * @brief Конструктор константного итератора
         * @param i Базовый итератор
         */
        ConstIterator(const Iterator& i) : it(i) {}
        /**
         * @brief Оператор сравнения ==
         * 
         * @return bool Значение true если итераторы равны, false если не равны
         */
        const std::pair<Key, Value>& operator*() const { return *it; }
        /**
         * @brief Оператор сравнения !=
         * 
         * @return bool Значение false если итераторы равны, true если не равны
         */
        const std::pair<Key, Value>* operator->() const { return it.operator->(); }

        bool operator==(const ConstIterator& rhs) const { return it == rhs.it; }
        bool operator!=(const ConstIterator& rhs) const { return it != rhs.it; }
        /**
         * @brief Оператор инкремент
         * 
         * @return ConstIterator& Ссылка на следующий элемент.
         */
        ConstIterator& operator++() { ++it; return *this; }
    };

    using iterator = Iterator; /**< Тип итератора */
    using const_iterator = ConstIterator; /**< Тип константного итератора */

    /**
     * @brief Конструктор по умолчанию
     * 
     * Создает пустую таблицу с начальным размером INITIAL_CAP.
     */
    Table() : bucket_count(INITIAL_CAP), element_count(0) {
        buckets = new Node*[bucket_count]();
    }

    /**
     * @brief Деструктор
     * 
     * Освобождает всю выделенную память.
     */
    ~Table() {
        clear();
        delete[] buckets;
    }


    /**
     * @brief Конструктор копирования
     * @param other Таблица для копирования
     */
    Table(const Table& other) : bucket_count(other.bucket_count), element_count(other.element_count) {
        buckets = new Node*[bucket_count]();
        for (size_t i = 0; i < bucket_count; i++) {
            Node* src = other.buckets[i];
            Node* prev = nullptr;
            while (src) {
                Node* new_node = new Node(src->data);
                if (!prev) buckets[i] = new_node;
                else prev->next = new_node;
                prev = new_node;
                src = src->next;
            }
        }
    }

    /**
     * @brief Оператор присваивания копированием
     * @param other Таблица для копирования
     * @return Ссылка на текущий объект
     */
    Table& operator=(const Table& other) {
        if (this == &other) return *this;

        clear();
        delete[] buckets;
        bucket_count = other.bucket_count;
        element_count = other.element_count;
        buckets = new Node*[bucket_count]();

        for (size_t i = 0; i < bucket_count; i++) {
            Node* src = other.buckets[i];
            Node* prev = nullptr;
            while (src) {
                Node* new_node = new Node(src->data);
                if (!prev) buckets[i] = new_node;
                else prev->next = new_node;
                prev = new_node;
                src = src->next;
            }
        }
        return *this;
    }

    /**
     * @brief Удалить все элементы из таблицы
     * 
     * Очищает таблицу, освобождая память всех узлов.
     */
    void clear() {
        for (size_t i = 0; i < bucket_count; i++) {
            free_chain(buckets[i]);
            buckets[i] = nullptr;
        }
        element_count = 0;
    }
    /**
     * @brief Вставить или обновить элемент
     * 
     * Если ключ уже существует, обновляет соответствующее значение.
     * Иначе добавляет новую пару ключ-значение.
     * 
     * @param key Ключ элемента
     * @param value Значение элемента
     */
    void insert(const Key& key, const Value& value) {
        maybe_rehash();
        size_t idx = hash_key(key);

        Node* n = buckets[idx];
        while (n) {
            if (n->data.first == key) {
                n->data.second = value;
                return;
            }
            n = n->next;
        }

        Node* new_node = new Node({ key, value });
        new_node->next = buckets[idx];
        buckets[idx] = new_node;
        element_count++;
    }
    /**
     * @brief Удалить элемент по ключу
     * @param key Ключ удаляемого элемента
     * @return true если элемент был найден и удален, false в противном случае
     */
    bool erase(const Key& key) {
        size_t idx = hash_key(key);
        Node* n = buckets[idx];
        Node* prev = nullptr;

        while (n) {
            if (n->data.first == key) {
                if (prev) prev->next = n->next;
                else buckets[idx] = n->next;
                delete n;
                element_count--;
                return true;
            }
            prev = n;
            n = n->next;
        }
        return false;
    }
    /**
     * @brief Удалить элемент по итератору
     * @param pos Итератор на удаляемый элемент
     * @return Итератор на следующий элемент после удаленного
     * 
     * @warning Поведение неопределено, если pos равен end()
     */
    iterator erase(iterator pos) {
        if (pos == end()) return pos;
        Key key = pos->first;
        ++pos;
        erase(key);
        return pos;
    }
    /**
     * @brief Удалить диапазон элементов
     * @param first Начало диапазона
     * @param last Конец диапазона (не включается)
     * @return Итератор на элемент после последнего удаленного
     */
    iterator erase(iterator first, iterator last) {
        while (first != last)
            first = erase(first);
        return last;
    }
    /**
     * @brief Найти элемент по ключу
     * @param key Ключ для поиска
     * @return Указатель на значение или nullptr, если ключ не найден
     */
    Value* find(const Key& key) {
        size_t idx = hash_key(key);
        Node* n = buckets[idx];
        while (n) {
            if (n->data.first == key)
                return &n->data.second;
            n = n->next;
        }
        return nullptr;
    }
    /**
     * @brief Найти элемент по ключу (константная версия)
     * @param key Ключ для поиска
     * @return Константный указатель на значение или nullptr, если ключ не найден
     */
    const Value* find(const Key& key) const {
        size_t idx = hash_key(key);
        Node* n = buckets[idx];
        while (n) {
            if (n->data.first == key)
                return &n->data.second;
            n = n->next;
        }
        return nullptr;
    }
    /**
     * @brief Оператор доступа к значению по ключу
     * 
     * Если ключ не существует, создает элемент с ключом и значением по умолчанию.
     * 
     * @param key Ключ элемента
     * @return Ссылка на значение элемента
     */
    Value& operator[](const Key& key) {
        Value* found = find(key);
        if (found) return *found;
        insert(key, Value{});
        return *find(key);
    }
    /**
     * @brief Получить итератор на начало таблицы
     * @return Итератор на первый элемент таблицы
     */
    iterator begin() { return Iterator(this, 0, nullptr); }
    /**
     * @brief Получить итератор на конец таблицы
     * @return Итератор на позицию после последнего элемента
     */
    iterator end() { return Iterator(this, bucket_count, nullptr); }
    /**
     * @brief Получить константный итератор на начало таблицы
     * @return Константный итератор на первый элемент таблицы
     */
    const_iterator begin() const { return ConstIterator(Iterator(const_cast<Table*>(this), 0, nullptr)); }
    /**
     * @brief Получить константный итератор на конец таблицы
     * @return Константный итератор на позицию после последнего элемента
     */
    const_iterator end() const { return ConstIterator(Iterator(const_cast<Table*>(this), bucket_count, nullptr)); }
    /**
     * @brief Получить количество элементов в таблице
     * @return Количество элементов
     */
    size_t size() const { return element_count; }
    /**
     * @brief Проверить, пуста ли таблица
     * @return true если таблица пуста, false в противном случае
     */
    bool empty() const { return element_count == 0; }
};

/**
 * @brief Специализация хеш-функции для пары string и size_t
 * 
 * Позволяет использовать std::pair<std::string, size_t> в качестве ключа в Table.
 */
namespace std {
template<>
struct hash<std::pair<std::string, size_t>> {
    /**
     * @brief Оператор вычисления хеша для пары
     * @param p Пара для хеширования
     * @return Хеш-значение
     */
    size_t operator()(const std::pair<std::string, size_t>& p) const {
        return hash<string>{}(p.first) ^ (hash<size_t>{}(p.second) << 1);
    }
};
}
