#ifndef TABLE_H
#define TABLE_H

#include <memory>
#include <cstddef>
#include <iterator>
#include <functional>
#include <string>

template<typename Key, typename Value>
class Table;

template<typename Key, typename Value>
class TableIterator;

template<typename Key, typename Value>
class TableConstIterator;

template<typename Key, typename Value>
struct TableNode {
    std::pair<Key, std::shared_ptr<Value>> data;
    std::unique_ptr<TableNode> next;

    TableNode(const std::pair<Key, std::shared_ptr<Value>>& item)
        : data(item), next(nullptr) {}
};

template<typename Key, typename Value>
class TableIterator {
private:
    TableNode<Key, Value>* current_node;
    Table<Key, Value>* table;
    size_t current_bucket;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = std::pair<Key, std::shared_ptr<Value>>;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;

    TableIterator();
    TableIterator(TableNode<Key, Value>* node, Table<Key, Value>* t, size_t bucket_idx);
    TableIterator(const TableIterator& other);

    TableIterator& operator=(const TableIterator& other);
    bool operator==(const TableIterator& other) const;
    bool operator!=(const TableIterator& other) const;

    reference operator*() const;
    pointer operator->() const;
    TableIterator& operator++();
    TableIterator operator++(int);

private:
    void advance_to_next_valid_node();
};

template<typename Key, typename Value>
class Table {
private:
    static constexpr size_t INITIAL_CAPACITY = 16;
    static const float LOAD_FACTOR_THRESHOLD;

    std::unique_ptr<std::unique_ptr<TableNode<Key, Value>>[]> buckets;
    size_t bucket_count;
    size_t element_count;

    size_t hash_function(const Key& key) const;

    Key1 get_name_from_key(const Key& key) const;

    bool same_name(const Key& key1, const Key& key2) const;

    void resize();

public:
    using key_type = Key;
    using mapped_type = std::shared_ptr<Value>;
    using value_type = std::pair<Key, std::shared_ptr<Value>>;
    using size_type = size_t;
    using difference_type = std::ptrdiff_t;
    using reference = value_type&;
    using const_reference = const value_type&;
    using iterator = TableIterator<Key, Value>;
    using const_iterator = TableConstIterator<Key, Value>;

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
    size_type erase(const Key& key);
    iterator erase(const_iterator first, const_iterator last);

    void clear();
    void swap(Table& other);

    iterator find(const Key& key);
    const_iterator find(const Key& key) const;
    size_type count(const Key& key) const;

    mapped_type& at(const Key& key);
    const mapped_type& at(const Key& key) const;
    mapped_type& operator[](const Key& key);
    mapped_type& operator[](Key&& key);

    [[nodiscard]] size_type bucket_size(size_type n) const;
    size_type bucket(const Key& key) const;
};

template<typename Key, typename Value>
class TableConstIterator {
private:
    const TableNode<Key, Value>* current_node;
    const Table<Key, Value>* table;
    size_t current_bucket;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = const std::pair<Key, std::shared_ptr<Value>>;
    using difference_type = std::ptrdiff_t;
    using pointer = const value_type*;
    using reference = const value_type&;

    TableConstIterator();
    TableConstIterator(const TableNode<Key, Value>* node, const Table<Key, Value>* t, size_t bucket_idx);
    TableConstIterator(const TableConstIterator& other);
    TableConstIterator(const TableIterator<Key, Value>& other);

    TableConstIterator& operator=(const TableConstIterator& other);
    bool operator==(const TableConstIterator& other) const;
    bool operator!=(const TableConstIterator& other) const;

    reference operator*() const;
    pointer operator->() const;
    TableConstIterator& operator++();
    TableConstIterator operator++(int);

private:
    void advance_to_next_valid_node();
};

template<typename Key, typename Value>
const float Table<Key, Value>::LOAD_FACTOR_THRESHOLD = 0.75f;

#endif // TABLE_H