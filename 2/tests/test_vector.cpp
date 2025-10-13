//
// Created by kairos on 10/13/25.
//

#include <gtest/gtest.h>
#include "Vector/MyVector.h"
#include <string>
#include <utility>

struct Dummy {
    static inline int ctorCount = 0;
    static inline int dtorCount = 0;
    int value{};
    Dummy() : value(0) { ++ctorCount; }
    explicit Dummy(const int v) : value(v) { ++ctorCount; }
    Dummy(const Dummy& o) : value(o.value) { ++ctorCount; }
    Dummy(Dummy&& o) noexcept : value(o.value) { o.value = -1; ++ctorCount; }
    Dummy& operator=(const Dummy& o) = default;
    Dummy& operator=(Dummy&& o) noexcept { value = o.value; o.value = -1; return *this; }
    ~Dummy() { ++dtorCount; }
};

TEST(MyVectorTest, DefaultConstructor) {
    const MyVector<int> v;
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.size(), 0);
    EXPECT_EQ(v.capacity(), 0);
}

TEST(MyVectorTest, CapacityConstructor) {
    const MyVector<int> v(5);
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.capacity(), 5);
}

TEST(MyVectorTest, CopyConstructor) {
    MyVector<int> v;
    v.push_back(10);
    v.push_back(20);
    MyVector<int> copy(v);
    EXPECT_EQ(copy.size(), 2);
    EXPECT_EQ(copy[0], 10);
    EXPECT_EQ(copy[1], 20);
}

TEST(MyVectorTest, MoveConstructor) {
    MyVector<int> v;
    v.push_back(5);
    MyVector<int> moved(std::move(v));
    EXPECT_EQ(moved.size(), 1);
    EXPECT_EQ(moved[0], 5);
    EXPECT_EQ(v.size(), 0);
}

TEST(MyVectorTest, CopyAssignment) {
    MyVector<int> a;
    a.push_back(1);
    MyVector<int> b;
    b.push_back(2);
    b = a;
    EXPECT_EQ(b[0], 1);
}

TEST(MyVectorTest, MoveAssignment) {
    MyVector<int> a;
    a.push_back(42);
    MyVector<int> b = std::move(a);
    EXPECT_EQ(b[0], 42);
    EXPECT_EQ(a.size(), 0);
}

TEST(MyVectorTest, PushBackCopyAndMove) {
    MyVector<std::string> v;
    std::string s = "abc";
    v.push_back(s); // copy
    v.push_back(std::move(s)); // move
    EXPECT_EQ(v.size(), 2);
    EXPECT_EQ(v[0], "abc");
    EXPECT_EQ(v[1], "abc");
}

TEST(MyVectorTest, OperatorIndex) {
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    v[1] = 10;
    EXPECT_EQ(v[1], 10);
    const MyVector<int> cv = v;
    EXPECT_EQ(cv[1], 10);
}

TEST(MyVectorTest, AtMethod) {
    MyVector<int> v;
    v.push_back(7);
    EXPECT_EQ(v.at(0), 7);
    EXPECT_THROW(v.at(5), std::out_of_range);
}

TEST(MyVectorTest, ReserveIncrease) {
    MyVector<int> v;
    v.push_back(1);
    v.reserve(10);
    EXPECT_GE(v.capacity(), 10);
    EXPECT_EQ(v.size(), 1);
}

TEST(MyVectorTest, ReserveDecreaseThrows) {
    MyVector<int> v(5);
    EXPECT_THROW(v.reserve(2), std::invalid_argument);
}

TEST(MyVectorTest, PopBackAndEmptyThrows) {
    MyVector<int> v;
    v.push_back(99);
    EXPECT_EQ(v.size(), 1);
    v.pop_back();
    EXPECT_TRUE(v.empty());
    EXPECT_THROW(v.pop_back(), std::out_of_range);
}

TEST(MyVectorTest, Clear) {
    Dummy::ctorCount = Dummy::dtorCount = 0;
    {
        MyVector<Dummy> v;
        v.push_back(Dummy(1));
        v.push_back(Dummy(2));
        EXPECT_EQ(v.size(), 2);
        v.clear();
        EXPECT_TRUE(v.empty());
    }
    EXPECT_GE(Dummy::dtorCount, 2);
}

TEST(MyVectorTest, Swap) {
    MyVector<int> a;
    MyVector<int> b;
    a.push_back(1);
    swap(a, b);
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(b[0], 1);
}

TEST(MyVectorTest, BeginEndIterators) {
    MyVector<int> v;
    v.push_back(5);
    v.push_back(10);
    int sum = 0;
    for (const int & it : v) {
        sum += it;
    }
    EXPECT_EQ(sum, 15);
    const MyVector<int> cv = v;
    EXPECT_EQ(*(cv.begin()), 5);
}

TEST(MyVectorTest, EraseSingleElement) {
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.erase(v.begin() + 1);
    EXPECT_EQ(v.size(), 2);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 3);
}

TEST(MyVectorTest, EraseRange) {
    MyVector<int> v;
    for (int i = 0; i < 5; i++) v.push_back(i);
    const auto it = v.erase(v.begin() + 1, v.begin() + 4);
    EXPECT_EQ(v.size(), 2);
    EXPECT_EQ(v[0], 0);
    EXPECT_EQ(v[1], 4);
    EXPECT_EQ(it, v.begin() + 1);
}

TEST(MyVectorTest, EraseOutOfRangeThrows) {
    MyVector<int> v;
    v.push_back(1);
    EXPECT_THROW(v.erase(v.begin() - 1), std::out_of_range);
    EXPECT_THROW(v.erase(v.end()), std::out_of_range);
}

TEST(MyVectorTest, EraseRangeInvalidThrows) {
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    EXPECT_THROW(v.erase(v.end(), v.begin()), std::out_of_range);
}

TEST(MyVectorTest, EraseEmptyRangeNoOp) {
    MyVector<int> v;
    v.push_back(1);
    const auto it = v.erase(v.begin(), v.begin());
    EXPECT_EQ(it, v.begin());
    EXPECT_EQ(v.size(), 1);
}

TEST(MyVectorTest, DestructorCalled) {
    Dummy::ctorCount = Dummy::dtorCount = 0;
    {
        MyVector<Dummy> v;
        v.push_back(Dummy(1));
        v.push_back(Dummy(2));
    }
    EXPECT_EQ(Dummy::ctorCount, Dummy::dtorCount);
}
