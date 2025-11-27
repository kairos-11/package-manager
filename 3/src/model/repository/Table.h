#ifndef TABLE_H
#define TABLE_H

#include <memory>
#include <cstddef>
#include <iterator>
#include <functional>
#include <string>

// Forward declaration for iterator classes
template<typename Key1, typename Key2, typename Value>
class Table;

template<typename Key1, typename Key2, typename Value>
class TableIterator;

template<typename Key1, typename Key2, typename Value>
class TableConstIterator;

// Node structure for chaining in hash table
template<typename Key1, typename Key2, typename Value>
struct TableNode {
    std::pair<std::pair<Key1, Key2>, std::shared_ptr<Value>> data;
    std::unique_ptr<TableNode<Key1, Key2, Value>> next;

    TableNode(const std::pair<std::pair<Key1, Key2>, std::shared_ptr<Value>>& item)
        : data(item), next(nullptr) {}
};

// Iterator class for Table
template<typename Key1, typename Key2, typename Value>
class TableIterator {
private:
    TableNode<Key1, Key2, Value>* current_node;
    Table<Key1, Key2, Value>* table;
    size_t current_bucket;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = std::pair<std::pair<Key1, Key2>, std::shared_ptr<Value>>;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;

    TableIterator();
    TableIterator(TableNode<Key1, Key2, Value>* node, Table<Key1, Key2, Value>* t, size_t bucket_idx);
    TableIterator(const TableIterator& other);

    TableIterator& operator=(const TableIterator& other);
    bool operator==(const TableIterator& other) const;
    bool operator!=(const TableIterator& other) const;

    reference operator*() const;
    pointer operator->() const;
    TableIterator& operator++();      // Pre-increment
    TableIterator operator++(int);    // Post-increment

private:
    void advance_to_next_valid_node();
};

// Const Iterator class for Table
template<typename Key1, typename Key2, typename Value>
class TableConstIterator {
private:
    const TableNode<Key1, Key2, Value>* current_node;
    const Table<Key1, Key2, Value>* table;
    size_t current_bucket;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = const std::pair<std::pair<Key1, Key2>, std::shared_ptr<Value>>;
    using difference_type = std::ptrdiff_t;
    using pointer = const value_type*;
    using reference = const value_type&;

    TableConstIterator();
    TableConstIterator(const TableNode<Key1, Key2, Value>* node, const Table<Key1, Key2, Value>* t, size_t bucket_idx);
    TableConstIterator(const TableConstIterator& other);
    TableConstIterator(const TableIterator<Key1, Key2, Value>& other);

    TableConstIterator& operator=(const TableConstIterator& other);
    bool operator==(const TableConstIterator& other) const;
    bool operator!=(const TableConstIterator& other) const;

    reference operator*() const;
    pointer operator->() const;
    TableConstIterator& operator++();      // Pre-increment
    TableConstIterator operator++(int);    // Post-increment

private:
    void advance_to_next_valid_node();
};

template<typename Key1, typename Key2, typename Value>
class Table {
private:
    static const size_t INITIAL_CAPACITY = 16;
    static const float LOAD_FACTOR_THRESHOLD;

    std::unique_ptr<std::unique_ptr<TableNode<Key1, Key2, Value>>[]> buckets;
    size_t bucket_count;
    size_t element_count;

    size_t hash_function(const std::pair<Key1, Key2>& key) const;

    Key1 get_name_from_key(const std::pair<Key1, Key2>& key) const;

    bool same_name(const std::pair<Key1, Key2>& key1, const std::pair<Key1, Key2>& key2) const;

    void resize();

public:
    using key_type = std::pair<Key1, Key2>;
    using mapped_type = std::shared_ptr<Value>;
    using value_type = std::pair<std::pair<Key1, Key2>, std::shared_ptr<Value>>;
    using size_type = size_t;
    using difference_type = std::ptrdiff_t;
    using reference = value_type&;
    using const_reference = const value_type&;
    using iterator = TableIterator<Key1, Key2, Value>;
    using const_iterator = TableConstIterator<Key1, Key2, Value>;

    Table();
    explicit Table(size_t initial_capacity);
    Table(const Table& other);
    Table(Table&& other) noexcept;

    Table& operator=(const Table& other);
    Table& operator=(Table&& other) noexcept;

    ~Table();

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

    bool empty() const;
    size_type size() const;
    size_type bucket_count() const;

    std::pair<iterator, bool> insert(const value_type& value);
    std::pair<iterator, bool> insert(value_type&& value);

    iterator erase(iterator pos);
    iterator erase(const_iterator pos);
    size_type erase(const std::pair<Key1, Key2>& key);
    iterator erase(const_iterator first, const_iterator last);

    void clear();
    void swap(Table& other);

    iterator find(const std::pair<Key1, Key2>& key);
    const_iterator find(const std::pair<Key1, Key2>& key) const;
    size_type count(const std::pair<Key1, Key2>& key) const;
    
    mapped_type& at(const std::pair<Key1, Key2>& key);
    const mapped_type& at(const std::pair<Key1, Key2>& key) const;
    mapped_type& operator[](const std::pair<Key1, Key2>& key);
    mapped_type& operator[](std::pair<Key1, Key2>&& key);

    size_type bucket_size(size_type n) const;
    size_type bucket(const std::pair<Key1, Key2>& key) const;
};

template<typename Key1, typename Key2, typename Value>
const float Table<Key1, Key2, Value>::LOAD_FACTOR_THRESHOLD = 0.75f;

#endif // TABLE_H