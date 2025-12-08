#pragma once

#include <cstddef>
#include <iterator>
#include <functional>
#include <stdexcept>
#include <utility>

template<typename Key, typename Value>
class Table {
private:
    struct Node {
        std::pair<Key, Value> data;
        Node* next;

        explicit Node(const std::pair<Key, Value>& p)
            : data(p), next(nullptr) {}
    };

    Node** buckets;
    size_t bucket_count;
    size_t element_count;

    static constexpr float LOAD_FACTOR_THRESHOLD = 0.75f;
    static constexpr size_t INITIAL_CAP = 8;

    size_t hash_key(const Key& key) const {
        return std::hash<Key>{}(key) % bucket_count;
    }

    void free_chain(Node* n) {
        while (n) {
            Node* tmp = n->next;
            delete n;
            n = tmp;
        }
    }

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

    void maybe_rehash() {
        if (element_count >= bucket_count * LOAD_FACTOR_THRESHOLD) {
            rehash(bucket_count * 2);
        }
    }

public:
    class Iterator {
    private:
        Table* table;
        size_t bucket;
        Node* node;

        void advance_bucket() {
            while (bucket < table->bucket_count && table->buckets[bucket] == nullptr)
                bucket++;
            node = (bucket < table->bucket_count) ? table->buckets[bucket] : nullptr;
        }

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = std::pair<Key, Value>;
        using pointer = value_type*;
        using reference = value_type&;
        using difference_type = std::ptrdiff_t;

        Iterator(Table* t = nullptr, size_t b = 0, Node* n = nullptr)
            : table(t), bucket(b), node(n) {
            if (table && !node && bucket < table->bucket_count)
                advance_bucket();
        }

        reference operator*() const { return node->data; }
        pointer operator->() const { return &node->data; }

        bool operator==(const Iterator& rhs) const { return node == rhs.node; }
        bool operator!=(const Iterator& rhs) const { return node != rhs.node; }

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

    class ConstIterator {
        Iterator it;

    public:
        ConstIterator(const Iterator& i) : it(i) {}
        const std::pair<Key, Value>& operator*() const { return *it; }
        const std::pair<Key, Value>* operator->() const { return it.operator->(); }

        bool operator==(const ConstIterator& rhs) const { return it == rhs.it; }
        bool operator!=(const ConstIterator& rhs) const { return it != rhs.it; }

        ConstIterator& operator++() { ++it; return *this; }
    };

    using iterator = Iterator;
    using const_iterator = ConstIterator;

    Table() : bucket_count(INITIAL_CAP), element_count(0) {
        buckets = new Node*[bucket_count]();
    }

    ~Table() {
        clear();
        delete[] buckets;
    }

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

    void clear() {
        for (size_t i = 0; i < bucket_count; i++) {
            free_chain(buckets[i]);
            buckets[i] = nullptr;
        }
        element_count = 0;
    }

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

    iterator erase(iterator pos) {
        if (pos == end()) return pos;
        Key key = pos->first;
        ++pos;
        erase(key);
        return pos;
    }

    iterator erase(iterator first, iterator last) {
        while (first != last)
            first = erase(first);
        return last;
    }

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

    Value& operator[](const Key& key) {
        Value* found = find(key);
        if (found) return *found;
        insert(key, Value{});
        return *find(key);
    }

    iterator begin() { return Iterator(this, 0, nullptr); }
    iterator end() { return Iterator(this, bucket_count, nullptr); }
    const_iterator begin() const { return ConstIterator(Iterator(const_cast<Table*>(this), 0, nullptr)); }
    const_iterator end() const { return ConstIterator(Iterator(const_cast<Table*>(this), bucket_count, nullptr)); }

    size_t size() const { return element_count; }
    bool empty() const { return element_count == 0; }
};

namespace std {
template<>
struct hash<std::pair<std::string, size_t>> {
    size_t operator()(const std::pair<std::string, size_t>& p) const {
        return hash<string>{}(p.first) ^ (hash<size_t>{}(p.second) << 1);
    }
};
}
