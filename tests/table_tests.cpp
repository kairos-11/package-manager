// Table_test.cpp
#include <gtest/gtest.h>
#include <string>
#include <utility>
#include "../src/model/repository/Table.h"

using StringTable = Table<std::string, int>;
using PairTable = Table<std::pair<std::string, size_t>, double>;

class TableTest : public ::testing::Test {
protected:
    void TearDown() override {
    }
};

// Default constructor
TEST_F(TableTest, DefaultConstructor) {
    StringTable t;
    EXPECT_EQ(0u, t.size());
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(t.begin(), t.end());
}

// Insert new elements
TEST_F(TableTest, InsertNewElements) {
    StringTable t;
    t.insert("apple", 1);
    t.insert("banana", 2);
    t.insert("cherry", 3);

    EXPECT_EQ(3u, t.size());
    EXPECT_FALSE(t.empty());

    EXPECT_EQ(1, *t.find("apple"));
    EXPECT_EQ(2, *t.find("banana"));
    EXPECT_EQ(3, *t.find("cherry"));
    EXPECT_EQ(nullptr, t.find("date"));
}

// Insert overwrites existing key
TEST_F(TableTest, InsertOverwritesExisting) {
    StringTable t;
    t.insert("key", 10);
    t.insert("key", 20);

    EXPECT_EQ(1u, t.size());
    EXPECT_EQ(20, *t.find("key"));
}

// operator[] inserts default value if not found
TEST_F(TableTest, SubscriptOperatorInsertsDefault) {
    StringTable t;
    EXPECT_EQ(nullptr, t.find("newkey"));

    int& val = t["newkey"];
    val = 42;

    EXPECT_EQ(1u, t.size());
    EXPECT_EQ(42, t["newkey"]);
    EXPECT_EQ(42, *t.find("newkey"));
}

// operator[] returns existing value
TEST_F(TableTest, SubscriptOperatorReturnsExisting) {
    StringTable t;
    t.insert("exists", 100);
    EXPECT_EQ(100, t["exists"]);
    t["exists"] = 200;
    EXPECT_EQ(200, t["exists"]);
}

// find() returns nullptr if not found
TEST_F(TableTest, FindReturnsNullptrWhenMissing) {
    StringTable t;
    t.insert("a", 1);
    EXPECT_EQ(nullptr, t.find("b"));
}

// const find() works
TEST_F(TableTest, ConstFindWorks) {
    StringTable t;
    t.insert("x", 5);
    const StringTable& ct = t;
    EXPECT_NE(nullptr, ct.find("x"));
    EXPECT_EQ(5, *ct.find("x"));
    EXPECT_EQ(nullptr, ct.find("y"));
}

// erase() by key returns true/false correctly
TEST_F(TableTest, EraseByKey) {
    StringTable t;
    t.insert("a", 1);
    t.insert("b", 2);

    EXPECT_FALSE(t.erase("c"));  // not found
    EXPECT_EQ(2u, t.size());

    EXPECT_TRUE(t.erase("a"));
    EXPECT_EQ(1u, t.size());
    EXPECT_EQ(nullptr, t.find("a"));
    EXPECT_NE(nullptr, t.find("b"));
}

// erase() by iterator
TEST_F(TableTest, EraseByIterator) {
    StringTable t;
    t.insert("first", 1);
    t.insert("second", 2);
    t.insert("third", 3);

    auto it = t.begin();
    ++it;  // point to some element

    std::string key_to_erase = it->first;
    auto next_it = t.erase(it);
    
    EXPECT_EQ(2u, t.size());
    EXPECT_NE(next_it, t.end());
    EXPECT_EQ(nullptr, t.find(key_to_erase));
}

// erase() range
TEST_F(TableTest, EraseRange) {
    StringTable t;
    t.insert("a", 1);
    t.insert("b", 2);
    t.insert("c", 3);
    t.insert("d", 4);

    auto first = t.begin();
    auto last = first;
    ++last; ++last;  // erase first two

    t.erase(first, last);
    EXPECT_EQ(2u, t.size());
}

// clear()
TEST_F(TableTest, Clear) {
    StringTable t;
    t.insert("a", 1);
    t.insert("b", 2);
    EXPECT_EQ(2u, t.size());

    t.clear();
    EXPECT_EQ(0u, t.size());
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(t.begin(), t.end());
}

// Copy constructor
TEST_F(TableTest, CopyConstructor) {
    StringTable t1;
    t1.insert("x", 10);
    t1.insert("y", 20);

    StringTable t2(t1);
    EXPECT_EQ(2u, t2.size());
    EXPECT_EQ(10, *t2.find("x"));
    EXPECT_EQ(20, *t2.find("y"));

    // Modify original - copy should be independent
    t1.insert("x", 999);
    EXPECT_EQ(999, *t1.find("x"));
    EXPECT_EQ(10, *t2.find("x"));
}

// Assignment operator
TEST_F(TableTest, AssignmentOperator) {
    StringTable t1;
    t1.insert("k1", 100);
    t1.insert("k2", 200);

    StringTable t2;
    t2 = t1;

    EXPECT_EQ(2u, t2.size());
    EXPECT_EQ(100, *t2.find("k1"));

    // Self-assignment
    t2 = t2;
    EXPECT_EQ(2u, t2.size());

    // Modify source
    t1.clear();
    EXPECT_EQ(2u, t2.size());
}

// Iterator basic traversal
TEST_F(TableTest, IteratorTraversal) {
    StringTable t;
    t.insert("banana", 1);
    t.insert("apple", 2);
    t.insert("cherry", 3);

    std::vector<std::pair<std::string, int>> elements;
    for (auto it = t.begin(); it != t.end(); ++it) {
        elements.push_back(*it);
    }

    EXPECT_EQ(3u, elements.size());
    // Order not guaranteed, but all must be present
    int sum = 0;
    for (const auto& p : elements) {
        sum += p.second;
    }
    EXPECT_EQ(1 + 2 + 3, sum);
}

// Const iterator
TEST_F(TableTest, ConstIterator) {
    StringTable t;
    t.insert("a", 5);

    const StringTable& ct = t;
    auto it = ct.begin();
    EXPECT_EQ("a", it->first);
    EXPECT_EQ(5, it->second);
    ++it;
    EXPECT_EQ(it, ct.end());
}

// Empty table iterators
TEST_F(TableTest, EmptyTableIterators) {
    StringTable t;
    EXPECT_EQ(t.begin(), t.end());
}

// Rehashing triggers on load factor
TEST_F(TableTest, RehashingOnInsert) {
    StringTable t;
    // Insert enough to trigger at least one rehash (8 * 0.75 = 6)
    t.insert("key1", 1);
    t.insert("key2", 2);
    t.insert("key3", 3);
    t.insert("key4", 4);
    t.insert("key5", 5);
    t.insert("key6", 6);
    t.insert("key7", 7);

    // After rehash, all elements still accessible
    EXPECT_EQ(7u, t.size());
    EXPECT_NE(nullptr, t.find("key1"));
    EXPECT_NE(nullptr, t.find("key7"));

    // Insert more - should not crash
    t.insert("key8", 8);
    EXPECT_EQ(8u, t.size());
}

// Different keys can collide but are handled via chaining
TEST_F(TableTest, CollisionHandling) {
    Table<int, std::string> t;

    t.insert(1, "one");
    t.insert(9, "nine");
    t.insert(17, "seventeen");

    EXPECT_EQ(3u, t.size());
    EXPECT_EQ("one", *t.find(1));
    EXPECT_EQ("nine", *t.find(9));
    EXPECT_EQ("seventeen", *t.find(17));

    // Erase middle of chain
    EXPECT_TRUE(t.erase(9));
    EXPECT_EQ(2u, t.size());
    EXPECT_EQ("one", *t.find(1));
    EXPECT_EQ("seventeen", *t.find(17));
}

// Custom hash specialization works
TEST_F(TableTest, CustomHashForPair) {
    PairTable t;
    using P = std::pair<std::string, size_t>;

    t.insert(P("test", 1), 3.14);
    t.insert(P("test", 2), 2.718);

    EXPECT_EQ(2u, t.size());
    EXPECT_NE(nullptr, t.find(P("test", 1)));
    EXPECT_EQ(3.14, *t.find(P("test", 1)));
    EXPECT_EQ(2.718, *t.find(P("test", 2)));
}

// Destructor cleans up (valgrind-friendly, tested via no leaks)
TEST_F(TableTest, DestructorNoMemoryLeak) {
    {
        StringTable t;
        t.insert("leaktest", 999);
    }
    SUCCEED();
}

