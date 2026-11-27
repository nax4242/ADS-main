// Copyright 2026 Danila Puzanov

#include <gtest/gtest.h>
#include <string>
#include <utility>
#include "../lib_doubly_linked_list/doubly_linked_list.h"
#include "../tests/parameters.h"

#ifdef DOUBLY_LINKED_LIST_ITERATOR_TESTS

TEST(DoublyIteratorLoopTest, standart_for_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    int expected = 1;

    for (auto it = list.begin(); it != list.end(); it++) {
        EXPECT_EQ(*it, expected);
        expected++;
    }
}

TEST(DoublyIteratorLoopTest, range_based_for) {
    DoublyLinkedList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    int sum = 0;

    for (int x : list) {
        sum += x;
    }

    EXPECT_EQ(sum, 60);
}

TEST(DoublyIteratorLoopTest, multiply_in_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    for (auto it = list.begin(); it != list.end(); it++) {
        *it *= 10;
    }

    auto it = list.begin();

    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*(it + 1), 20);
    EXPECT_EQ(*(it + 2), 30);
}

TEST(DoublyIteratorLoopTest, standart_for_cycle_for_const) {
    DoublyLinkedList<int> list;

    list.push_back(5);
    list.push_back(15);

    const DoublyLinkedList<int>& clist = list;
    int sum = 0;

    for (auto it = clist.begin(); it != clist.end(); it++) {
        sum += *it;
    }

    EXPECT_EQ(sum, 20);
}

TEST(DoublyIteratorLoopTest, standart_for_cycle_for_empty) {
    DoublyLinkedList<int> empty_list;

    int count = 0;
    for (auto it = empty_list.begin(); it != empty_list.end(); it++) {
        count++;
    }

    EXPECT_EQ(count, 0);
}

TEST(DoublyIteratorLoopTest, reverse_for_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    int expected = 3;

    for (auto it = list.end(); it != list.begin();) {
        it--;
        EXPECT_EQ(*it, expected);
        expected--;
    }
}

TEST(DoublyIteratorLoopTest, reverse_for_cycle_for_const) {
    DoublyLinkedList<int> list;

    list.push_back(5);
    list.push_back(15);

    const DoublyLinkedList<int>& clist = list;
    int sum = 0;

    for (auto it = clist.end(); it != clist.begin();) {
        --it;
        sum += *it;
    }

    EXPECT_EQ(sum, 20);
}

TEST(DoublyIteratorLoopTest, minus_in_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.end();

    EXPECT_EQ(*(it - 1), 3);
    EXPECT_EQ(*(it - 2), 2);
    EXPECT_EQ(*(it - 3), 1);
}

namespace {
    bool is_const(int&) { return false; }
    bool is_const(const int&) { return true; }
}  // namespace

TEST(DoublyIteratorTest, const_iterator_is_const) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    const DoublyLinkedList<int>& clist = list;

    EXPECT_FALSE(is_const(*list.begin()));
    EXPECT_TRUE(is_const(*clist.begin()));
}

TEST(DoublyIteratorTest, increment_end_throws) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    EXPECT_THROW(++list.end(), std::out_of_range);
    EXPECT_THROW(list.end()++, std::out_of_range);
}

TEST(DoublyIteratorTest, decrement_begin_throws) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    EXPECT_THROW(--list.begin(), std::out_of_range);
    EXPECT_THROW(list.begin()--, std::out_of_range);
}

#endif
