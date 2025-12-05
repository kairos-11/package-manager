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
    std::unique_ptr<TableNode<Key, Value>> next;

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
    using value_type = std::pair<const Key, std::shared_ptr<Value>>;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;

    TableIterator() : current_node(nullptr), table(nullptr), current_bucket(0) {}
    TableIterator(TableNode<Key, Value>* node, Table<Key, Value>* t, size_t bucket_idx):
        table(t),
        current_node(node),
        current_bucket(bucket_idx){};
    TableIterator(const TableIterator& other) :
        current_node(other.current_node),
        table(other.table),
        current_bucket(other.current_bucket) {}

    TableIterator& operator=(const TableIterator& other) {
        if (this != &other) {
            current_node = other.current_node;
            table = other.table;
            current_bucket = other.current_bucket;
        }
        return *this;
    }
    bool operator==(const TableIterator& other) const {
        return current_node == other.current_node;
    };
    bool operator!=(const TableIterator& other) const {
        return current_node != other.current_node;
    };

    reference operator*() const {
        return *current_node;
    };

    pointer operator->() const {
        return current_node;
    };

    TableIterator& operator++() {
        if (current_node && current_node->next){
            current_node = current_node->next;
        } else {
            advance_to_next_valid_node();
        }
        return *this;
    };

    TableIterator operator++(int) {
        TableIterator tmp = *this;
        ++(*this);
        return tmp;
    };

private:
    void advance_to_next_valid_node() {
        if (!table)
            return;

        current_bucket++;
        while(current_bucket < table->bucket_count && table->buckets[current_bucket] == nullptr){
            current_bucket++;
        }

        if (current_bucket < table->bucket_count){
            current_node = table->buckets[current_bucket];
        } else {
            current_node = nullptr;
        }
    };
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

    TableConstIterator() : current_node(nullptr), table(nullptr), current_bucket(0) {}
    TableConstIterator(const TableNode<Key, Value>* node, const Table<Key, Value>* t, size_t bucket_idx):
        current_node(node),
        table(t),
        current_bucket(bucket_idx){};
    TableConstIterator(const TableConstIterator& other) :
        current_node(other.current_node),
        table(other.table),
        current_bucket(other.current_bucket) {}
    TableConstIterator(const TableIterator<Key, Value>& other) :
        current_node(other.current_node),
        table(other.table),
        current_bucket(other.current_bucket) {}

    TableConstIterator& operator=(const TableConstIterator& other) {
        if (this != &other) {
            current_node = other.current_node;
            table = other.table;
            current_bucket = other.current_bucket;
        }
        return *this;
    }
    bool operator==(const TableConstIterator& other) const {
        return current_node == other.current_node;
    };
    bool operator!=(const TableConstIterator& other) const {
        return current_node != other.current_node;
    };

    reference operator*() const {
        return *current_node;
    };
    pointer operator->() const {
        return current_node;
    };
    TableConstIterator& operator++() {
        if (current_node && current_node->next){
            current_node = current_node->next;
        } else {
            advance_to_next_valid_node();
        }
        return *this;
    };
    TableConstIterator operator++(int) {
        TableConstIterator tmp = *this;
        ++(*this);
        return tmp;
    };

private:
    void advance_to_next_valid_node() {
        if (!table)
            return;

        current_bucket++;
        while(current_bucket < table->bucket_count && table->buckets[current_bucket] == nullptr){
            current_bucket++;
        }

        if (current_bucket < table->bucket_count){
            current_node = table->buckets[current_bucket];
        } else {
            current_node = nullptr;
        }
    };
};

template<typename Key, typename Value>
class Table {
private:
    static const size_t INITIAL_CAPACITY = 16;
    static const float LOAD_FACTOR_THRESHOLD = 0.75f;

    std::unique_ptr<std::unique_ptr<TableNode<Key, Value>>[]> buckets;
    size_t bucket_count;
    size_t element_count;

    size_t hash_function(const Key& key) const {
        std::hash<Key> hasher;
        return hasher(key) % bucket_count;
    }

    void resize() {
        size_t old_bucket_count = bucket_count;
        auto old_buckets = std::move(buckets);
        bucket_count *= 2;
        buckets = std::make_unique<std::unique_ptr<TableNode<Key, Value>>[]>(bucket_count);

        // Rehash all elements
        for (size_t i = 0; i < old_bucket_count; ++i) {
            auto current = std::move(old_buckets[i]);
            while (current) {
                auto next = std::move(current->next);
                size_t new_bucket = hash_function(current->data.first);

                current->next = std::move(buckets[new_bucket]);
                buckets[new_bucket] = std::move(current);

                current = std::move(next);
            }
        }
    }

public:
    using mapped_type = std::shared_ptr<Value>;
    using value_type = std::pair<Key, std::shared_ptr<Value>>;
    using size_type = size_t;
    using difference_type = std::ptrdiff_t;
    using reference = value_type&;
    using const_reference = const value_type&;
    using iterator = TableIterator<Key, Value>;
    using const_iterator = TableConstIterator<Key, Value>;

    Table() : bucket_count(INITIAL_CAPACITY), element_count(0) {
        buckets = std::make_unique<std::unique_ptr<TableNode<Key, Value>>[]>(INITIAL_CAPACITY);
    }

    explicit Table(size_t initial_capacity) : bucket_count(initial_capacity), element_count(0) {
        buckets = std::make_unique<std::unique_ptr<TableNode<Key, Value>>[]>(initial_capacity);
    }

    Table(const Table& other) : bucket_count(other.bucket_count), element_count(other.element_count) {
        buckets = std::make_unique<std::unique_ptr<TableNode<Key, Value>>[]>(bucket_count);

        for (size_t i = 0; i < other.bucket_count; ++i) {
            if (other.buckets[i]) {
                auto* current_ptr = &buckets[i];
                auto other_current = other.buckets[i].get();

                while (other_current) {
                    *current_ptr = std::make_unique<TableNode<Key, Value>>(other_current->data);
                    current_ptr = &((*current_ptr)->next);
                    other_current = other_current->next.get();
                }
            }
        }
    }

    Table(Table&& other) noexcept : buckets(std::move(other.buckets)),
                                   bucket_count(other.bucket_count),
                                   element_count(other.element_count) {
        other.bucket_count = INITIAL_CAPACITY;
        other.element_count = 0;
        other.buckets = std::make_unique<std::unique_ptr<TableNode<Key, Value>>[]>(other.bucket_count);
    }

    Table& operator=(const Table& other) {
        if (this != &other) {
            Table temp(other);
            swap(temp);
        }
        return *this;
    }

    Table& operator=(Table&& other) noexcept {
        if (this != &other) {
            buckets = std::move(other.buckets);
            bucket_count = other.bucket_count;
            element_count = other.element_count;

            other.bucket_count = INITIAL_CAPACITY;
            other.element_count = 0;
            other.buckets = std::make_unique<std::unique_ptr<TableNode<Key, Value>>[]>(other.bucket_count);
        }
        return *this;
    }

    iterator begin() {
        for (size_t i = 0; i < bucket_count; ++i) {
            if (buckets[i]) {
                return iterator(buckets[i].get(), this, i);
            }
        }
        return end();
    }

    iterator end() {
        return iterator(nullptr, this, bucket_count);
    }

    const_iterator begin() const {
        for (size_t i = 0; i < bucket_count; ++i) {
            if (buckets[i]) {
                return const_iterator(buckets[i].get(), this, i);
            }
        }
        return end();
    }

    const_iterator end() const {
        return const_iterator(nullptr, this, bucket_count);
    }

    const_iterator cbegin() const {
        return begin();
    }

    const_iterator cend() const {
        return end();
    }

    bool empty() const {
        return element_count == 0;
    }

    size_type size() const {
        return element_count;
    }

    size_type max_size() const {
        return SIZE_MAX;
    }

    std::pair<iterator, bool> insert(const value_type& value) {
        if (element_count >= bucket_count * LOAD_FACTOR_THRESHOLD) {
            resize();
        }

        size_t bucket_idx = hash_function(value.first);
        auto* current = buckets[bucket_idx].get();

        while (current) {
            if (current->data.first == value.first) {
                return std::make_pair(iterator(current, this, bucket_idx), false);
            }
            current = current->next.get();
        }

        // Key doesn't exist, insert new node
        auto new_node = std::make_unique<TableNode<Key, Value>>(value);
        new_node->next = std::move(buckets[bucket_idx]);
        buckets[bucket_idx] = std::move(new_node);
        element_count++;

        return std::make_pair(iterator(buckets[bucket_idx].get(), this, bucket_idx), true);
    }

    std::pair<iterator, bool> insert(value_type&& value) {
        if (element_count >= bucket_count * LOAD_FACTOR_THRESHOLD) {
            resize();
        }

        size_t bucket_idx = hash_function(value.first);
        auto* current = buckets[bucket_idx].get();

        while (current) {
            if (current->data.first == value.first) {
                return std::make_pair(iterator(current, this, bucket_idx), false);
            }
            current = current->next.get();
        }

        // Key doesn't exist, insert new node
        auto new_node = std::make_unique<TableNode<Key, Value>>(std::move(value));
        new_node->next = std::move(buckets[bucket_idx]);
        buckets[bucket_idx] = std::move(new_node);
        element_count++;

        return std::make_pair(iterator(buckets[bucket_idx].get(), this, bucket_idx), true);
    }

    iterator erase(iterator pos) {
        if (pos == end()) {
            return end();
        }

        auto node = pos.current_node;
        auto key = node->data.first;
        size_t bucket_idx = hash_function(key);

        auto* current = buckets[bucket_idx].get();
        if (current == node) {
            buckets[bucket_idx] = std::move(current->next);
            element_count--;
            return ++pos;
        }

        while (current && current->next.get() != node) {
            current = current->next.get();
        }

        if (current) {
            current->next = std::move(node->next);
            element_count--;
        }

        // Find next valid iterator position
        size_t next_bucket = bucket_idx;
        if (current && current->next) {
            return iterator(current->next.get(), this, next_bucket);
        } else {
            // Move to next non-empty bucket
            next_bucket++;
            while (next_bucket < bucket_count && !buckets[next_bucket]) {
                next_bucket++;
            }

            if (next_bucket < bucket_count) {
                return iterator(buckets[next_bucket].get(), this, next_bucket);
            } else {
                return end();
            }
        }
    }

    iterator erase(const_iterator pos) {
        iterator it(const_cast<TableNode<Key, Value>*>(pos.current_node),
                   const_cast<Table*>(pos.table), pos.current_bucket);
        return erase(it);
    }

    size_type erase(const Key& key) {
        size_t bucket_idx = hash_function(key);
        auto* current = buckets[bucket_idx].get();

        if (!current) {
            return 0;
        }

        if (current->data.first == key) {
            buckets[bucket_idx] = std::move(current->next);
            element_count--;
            return 1;
        }

        while (current->next && current->next->data.first != key) {
            current = current->next.get();
        }

        if (current->next) {
            current->next = std::move(current->next->next);
            element_count--;
            return 1;
        }

        return 0;
    }

    iterator erase(const_iterator first, const_iterator last) {
        // For simplicity, just erase elements one by one
        auto current = first;
        while (current != last) {
            current = erase(current);
        }
        return iterator(const_cast<TableNode<Key, Value>*>(last.current_node),
                       const_cast<Table*>(last.table), last.current_bucket);
    }

    void clear() {
        for (size_t i = 0; i < bucket_count; ++i) {
            buckets[i] = nullptr;
        }
        element_count = 0;
    }

    void swap(Table& other) {
        std::swap(buckets, other.buckets);
        std::swap(bucket_count, other.bucket_count);
        std::swap(element_count, other.element_count);
    }

    iterator find(const Key& key) {
        size_t bucket_idx = hash_function(key);
        auto* current = buckets[bucket_idx].get();

        while (current) {
            if (current->data.first == key) {
                return iterator(current, this, bucket_idx);
            }
            current = current->next.get();
        }

        return end();
    }

    const_iterator find(const Key& key) const {
        size_t bucket_idx = hash_function(key);
        const auto* current = buckets[bucket_idx].get();

        while (current) {
            if (current->data.first == key) {
                return const_iterator(current, this, bucket_idx);
            }
            current = current->next.get();
        }

        return end();
    }

    size_type count(const Key& key) const {
        auto it = find(key);
        return (it != end()) ? 1 : 0;
    }

    mapped_type& at(const Key& key) {
        auto it = find(key);
        if (it == end()) {
            throw std::out_of_range("Key not found in Table");
        }
        return it->second;
    }

    const mapped_type& at(const Key& key) const {
        auto it = find(key);
        if (it == end()) {
            throw std::out_of_range("Key not found in Table");
        }
        return it->second;
    }

    mapped_type& operator[](const Key& key) {
        auto result = insert(std::make_pair(key, std::shared_ptr<Value>()));
        if (result.second) {
            result.first->second = std::make_shared<Value>();
        }
        return result.first->second;
    }

    mapped_type& operator[](Key&& key) {
        auto result = insert(std::make_pair(std::forward<Key>(key), std::shared_ptr<Value>()));
        if (result.second) {
            result.first->second = std::make_shared<Value>();
        }
        return result.first->second;
    }

    size_type bucket_count() const {
        return bucket_count;
    }

    size_type bucket_size(size_type n) const {
        if (n >= bucket_count) {
            return 0;
        }

        size_type count = 0;
        auto* current = buckets[n].get();
        while (current) {
            count++;
            current = current->next.get();
        }
        return count;
    }

    size_type bucket(const Key& key) const {
        return hash_function(key);
    }
};

template<typename Key, typename Value>
const float Table<Key, Value>::LOAD_FACTOR_THRESHOLD = 0.75f;

#endif // TABLE_H