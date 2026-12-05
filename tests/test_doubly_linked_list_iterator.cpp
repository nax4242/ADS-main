// Copyright 2026 Danila Puzanov

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <utility>
#include "../lib_doubly_linked_list/doubly_linked_list.h"
#include "../tests/parameters.h"

#ifdef DOUBLY_LINKED_LIST_ITERATOR_TESTS

namespace {

    bool is_const(int&) { return false; }
    bool is_const(const int&) { return true; }

    struct Point {
        int x;
        int y;
    };

}  // namespace

// ---------- прямой проход ----------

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
    EXPECT_EQ(expected, 4);
}

TEST(DoublyIteratorLoopTest, prefix_increment_for_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    int expected = 1;

    for (auto it = list.begin(); it != list.end(); ++it) {
        EXPECT_EQ(*it, expected);
        expected++;
    }
    EXPECT_EQ(expected, 4);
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

TEST(DoublyIteratorLoopTest, range_based_for_by_reference) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    for (int& x : list) {
        x *= 2;
    }

    int expected = 2;
    for (int x : list) {
        EXPECT_EQ(x, expected);
        expected += 2;
    }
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

TEST(DoublyIteratorLoopTest, range_based_for_for_const) {
    DoublyLinkedList<int> list;

    list.push_back(5);
    list.push_back(15);
    list.push_back(25);

    const DoublyLinkedList<int>& clist = list;
    int sum = 0;

    for (const int& x : clist) {
        sum += x;
    }

    EXPECT_EQ(sum, 45);
}

TEST(DoublyIteratorLoopTest, standart_for_cycle_for_empty) {
    DoublyLinkedList<int> empty_list;

    int count = 0;
    for (auto it = empty_list.begin(); it != empty_list.end(); it++) {
        count++;
    }

    EXPECT_EQ(count, 0);
}

TEST(DoublyIteratorLoopTest, range_based_for_for_empty) {
    DoublyLinkedList<int> empty_list;

    int count = 0;
    for (int x : empty_list) {
        (void)x;
        count++;
    }

    EXPECT_EQ(count, 0);
}

// ---------- обратный проход (rbegin / rend) ----------

TEST(DoublyIteratorReverseTest, reverse_for_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    int expected = 3;

    for (auto it = list.rbegin(); it != list.rend(); --it) {
        EXPECT_EQ(*it, expected);
        expected--;
    }
    EXPECT_EQ(expected, 0);
}

TEST(DoublyIteratorReverseTest, reverse_for_cycle_postfix) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    int expected = 3;

    for (auto it = list.rbegin(); it != list.rend(); it--) {
        EXPECT_EQ(*it, expected);
        expected--;
    }
    EXPECT_EQ(expected, 0);
}

TEST(DoublyIteratorReverseTest, reverse_for_cycle_for_const) {
    DoublyLinkedList<int> list;

    list.push_back(5);
    list.push_back(15);

    const DoublyLinkedList<int>& clist = list;
    int sum = 0;

    for (auto it = clist.rbegin(); it != clist.rend(); --it) {
        sum += *it;
    }

    EXPECT_EQ(sum, 20);
}

TEST(DoublyIteratorReverseTest, reverse_for_empty) {
    DoublyLinkedList<int> list;

    EXPECT_TRUE(list.rbegin() == list.rend());

    int count = 0;
    for (auto it = list.rbegin(); it != list.rend(); --it) {
        count++;
    }

    EXPECT_EQ(count, 0);
}

TEST(DoublyIteratorReverseTest, reverse_for_const_empty) {
    const DoublyLinkedList<int> list;

    EXPECT_TRUE(list.rbegin() == list.rend());
}

TEST(DoublyIteratorReverseTest, rbegin_points_to_last) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    EXPECT_EQ(*list.rbegin(), 3);
}

TEST(DoublyIteratorReverseTest, rbegin_equals_rend_for_one_element_after_step) {
    DoublyLinkedList<int> list;

    list.push_back(1);

    auto it = list.rbegin();
    EXPECT_EQ(*it, 1);

    --it;
    EXPECT_TRUE(it == list.rend());
}

TEST(DoublyIteratorReverseTest, minus_in_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.rbegin();

    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*(it - 1), 2);
    EXPECT_EQ(*(it - 2), 1);
}

TEST(DoublyIteratorReverseTest, minus_to_rend) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    EXPECT_TRUE(list.rbegin() - 3 == list.rend());
}

TEST(DoublyIteratorReverseTest, minus_equal_in_cycle) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    list.push_back(4);

    auto it = list.rbegin();
    it -= 2;

    EXPECT_EQ(*it, 2);
}

TEST(DoublyIteratorReverseTest, forward_then_reverse_match) {
    DoublyLinkedList<int> list;

    for (int i = 1; i <= 5; i++) {
        list.push_back(i);
    }

    int forward[5];
    int idx = 0;
    for (int x : list) {
        forward[idx++] = x;
    }

    idx = 4;
    for (auto it = list.rbegin(); it != list.rend(); --it) {
        EXPECT_EQ(*it, forward[idx]);
        idx--;
    }
    EXPECT_EQ(idx, -1);
}

// ---------- конструкторы и присваивание ----------

TEST(DoublyIteratorConstructorTest, default_constructor) {
    DoublyLinkedList<int>::iterator a;
    DoublyLinkedList<int>::iterator b;

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST(DoublyIteratorConstructorTest, default_constructor_for_const) {
    DoublyLinkedList<int>::const_iterator a;
    DoublyLinkedList<int>::const_iterator b;

    EXPECT_TRUE(a == b);
}

TEST(DoublyIteratorConstructorTest, default_iterator_equals_end) {
    DoublyLinkedList<int> list;
    list.push_back(1);

    DoublyLinkedList<int>::iterator it;

    EXPECT_TRUE(it == list.end());
}

TEST(DoublyIteratorConstructorTest, default_iterator_dereference_throws) {
    DoublyLinkedList<int>::iterator it;

    EXPECT_THROW(*it, std::out_of_range);
    EXPECT_THROW(++it, std::out_of_range);
    EXPECT_THROW(--it, std::out_of_range);
}

TEST(DoublyIteratorConstructorTest, constructor_from_node) {
    DoublyLinkedList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    DoublyLinkedList<int>::iterator it(list.find(20));

    EXPECT_EQ(*it, 20);
    EXPECT_EQ(*(it + 1), 30);
}

TEST(DoublyIteratorConstructorTest, constructor_from_head_is_begin) {
    DoublyLinkedList<int> list;

    list.push_back(10);
    list.push_back(20);

    DoublyLinkedList<int>::iterator it(list.find(10));

    EXPECT_TRUE(it == list.begin());
}

TEST(DoublyIteratorConstructorTest, constructor_from_tail_is_rbegin) {
    DoublyLinkedList<int> list;

    list.push_back(10);
    list.push_back(20);

    DoublyLinkedList<int>::iterator it(list.find(20));

    EXPECT_TRUE(it == list.rbegin());
}

TEST(DoublyIteratorConstructorTest, constructor_from_nullptr_is_end) {
    DoublyLinkedList<int> list;
    list.push_back(1);

    DoublyLinkedList<int>::iterator it(nullptr);

    EXPECT_TRUE(it == list.end());
    EXPECT_TRUE(it == list.rend());
}

TEST(DoublyIteratorConstructorTest, const_iterator_from_node) {
    DoublyLinkedList<int> list;
    list.push_back(7);

    DoublyLinkedList<int>::const_iterator it(list.find(7));

    EXPECT_EQ(*it, 7);
    EXPECT_TRUE(is_const(*it));
}

TEST(DoublyIteratorConstructorTest, copy_constructor) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto original = list.begin() + 1;
    auto copy(original);

    EXPECT_TRUE(copy == original);
    EXPECT_EQ(*copy, 2);
}

TEST(DoublyIteratorConstructorTest, copy_is_independent) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto original = list.begin();
    auto copy = original;
    ++copy;

    EXPECT_EQ(*original, 1);
    EXPECT_EQ(*copy, 2);
    EXPECT_TRUE(copy != original);
}

TEST(DoublyIteratorConstructorTest, copy_assignment) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto a = list.begin();
    auto b = list.end();

    b = a;

    EXPECT_TRUE(a == b);
    EXPECT_EQ(*b, 1);
}

TEST(DoublyIteratorConstructorTest, assignment_returns_reference_to_self) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto a = list.begin();
    auto b = list.end();

    auto& ref = (b = a);

    EXPECT_EQ(&ref, &b);
}

TEST(DoublyIteratorConstructorTest, self_assignment) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.begin() + 1;
    auto& ref = it;
    it = ref;

    EXPECT_EQ(*it, 2);
}

// ---------- begin / end ----------

TEST(DoublyIteratorTest, begin_equals_end_for_empty) {
    DoublyLinkedList<int> list;

    EXPECT_TRUE(list.begin() == list.end());
}

TEST(DoublyIteratorTest, begin_not_equals_end_for_nonempty) {
    DoublyLinkedList<int> list;
    list.push_back(1);

    EXPECT_TRUE(list.begin() != list.end());
}

TEST(DoublyIteratorTest, const_begin_end_for_empty) {
    const DoublyLinkedList<int> list;

    EXPECT_TRUE(list.begin() == list.end());
}

TEST(DoublyIteratorTest, begin_points_to_first) {
    DoublyLinkedList<int> list;

    list.push_back(7);
    list.push_back(8);
    list.push_back(9);

    EXPECT_EQ(*list.begin(), 7);
}

TEST(DoublyIteratorTest, end_equals_rend) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    EXPECT_TRUE(list.end() == list.rend());
}

TEST(DoublyIteratorTest, end_of_different_lists_are_equal) {
    DoublyLinkedList<int> a;
    DoublyLinkedList<int> b;

    a.push_back(1);
    b.push_back(1);

    EXPECT_TRUE(a.end() == b.end());
}

TEST(DoublyIteratorTest, begin_of_different_lists_are_not_equal) {
    DoublyLinkedList<int> a;
    DoublyLinkedList<int> b;

    a.push_back(1);
    b.push_back(1);

    EXPECT_TRUE(a.begin() != b.begin());
}

// ---------- const ----------

TEST(DoublyIteratorTest, const_iterator_is_const) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    const DoublyLinkedList<int>& clist = list;

    EXPECT_FALSE(is_const(*list.begin()));
    EXPECT_TRUE(is_const(*clist.begin()));
}

TEST(DoublyIteratorTest, const_reverse_iterator_is_const) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    const DoublyLinkedList<int>& clist = list;

    EXPECT_FALSE(is_const(*list.rbegin()));
    EXPECT_TRUE(is_const(*clist.rbegin()));
}

TEST(DoublyIteratorTest, write_through_iterator_changes_list) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    *(list.begin() + 1) = 100;

    EXPECT_EQ(*(list.begin() + 1), 100);
}

TEST(DoublyIteratorTest, dereference_of_const_iterator_object) {
    DoublyLinkedList<int> list;

    list.push_back(1);

    const auto it = list.begin();

    EXPECT_EQ(*it, 1);
    *it = 5;
    EXPECT_EQ(*list.begin(), 5);
}

// ---------- ++ / -- ----------

TEST(DoublyIteratorTest, prefix_increment_returns_new_value) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();
    auto& ref = ++it;

    EXPECT_EQ(*ref, 2);
    EXPECT_EQ(&ref, &it);
}

TEST(DoublyIteratorTest, postfix_increment_returns_old_value) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();
    auto old = it++;

    EXPECT_EQ(*old, 1);
    EXPECT_EQ(*it, 2);
}

TEST(DoublyIteratorTest, prefix_decrement_returns_new_value) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.rbegin();
    auto& ref = --it;

    EXPECT_EQ(*ref, 2);
    EXPECT_EQ(&ref, &it);
}

TEST(DoublyIteratorTest, postfix_decrement_returns_old_value) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.rbegin();
    auto old = it--;

    EXPECT_EQ(*old, 3);
    EXPECT_EQ(*it, 2);
}

TEST(DoublyIteratorTest, increment_last_gives_end) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.begin();
    ++it;
    ++it;

    EXPECT_TRUE(it == list.end());
}

TEST(DoublyIteratorTest, decrement_first_gives_rend) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.begin();
    --it;

    EXPECT_TRUE(it == list.rend());
}

TEST(DoublyIteratorTest, increment_and_decrement_cancel_out) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin() + 1;
    ++it;
    --it;

    EXPECT_EQ(*it, 2);
}

// ---------- += / -= / + / - ----------

TEST(DoublyIteratorTest, plus_equal) {
    DoublyLinkedList<int> list;

    for (int i = 1; i <= 4; i++) {
        list.push_back(i);
    }

    auto it = list.begin();
    it += 2;

    EXPECT_EQ(*it, 3);
}

TEST(DoublyIteratorTest, plus_equal_returns_reference_to_self) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.begin();
    auto& ref = (it += 1);

    EXPECT_EQ(&ref, &it);
}

TEST(DoublyIteratorTest, minus_equal) {
    DoublyLinkedList<int> list;

    for (int i = 1; i <= 4; i++) {
        list.push_back(i);
    }

    auto it = list.rbegin();
    it -= 3;

    EXPECT_EQ(*it, 1);
}

TEST(DoublyIteratorTest, minus_equal_returns_reference_to_self) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.rbegin();
    auto& ref = (it -= 1);

    EXPECT_EQ(&ref, &it);
}

TEST(DoublyIteratorTest, plus_zero_and_minus_zero) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.begin() + 1;

    EXPECT_TRUE(it + 0 == it);
    EXPECT_TRUE(it - 0 == it);
}

TEST(DoublyIteratorTest, plus_does_not_change_original) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();
    auto shifted = it + 2;

    EXPECT_EQ(*it, 1);
    EXPECT_EQ(*shifted, 3);
}

TEST(DoublyIteratorTest, minus_does_not_change_original) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.rbegin();
    auto shifted = it - 2;

    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*shifted, 1);
}

TEST(DoublyIteratorTest, begin_plus_size_equals_end) {
    DoublyLinkedList<int> list;

    for (int i = 1; i <= 5; i++) {
        list.push_back(i);
    }

    EXPECT_TRUE(list.begin() + list.size() == list.end());
}

TEST(DoublyIteratorTest, rbegin_minus_size_equals_rend) {
    DoublyLinkedList<int> list;

    for (int i = 1; i <= 5; i++) {
        list.push_back(i);
    }

    EXPECT_TRUE(list.rbegin() - list.size() == list.rend());
}

// ---------- == / != ----------

TEST(DoublyIteratorTest, equal_iterators) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    EXPECT_TRUE(list.begin() == list.begin());
    EXPECT_TRUE(list.end() == list.end());
    EXPECT_FALSE(list.begin() != list.begin());
}

TEST(DoublyIteratorTest, not_equal_iterators) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    EXPECT_TRUE(list.begin() != list.end());
    EXPECT_FALSE(list.begin() == list.end());
    EXPECT_TRUE(list.begin() != list.begin() + 1);
}

TEST(DoublyIteratorTest, forward_and_backward_meet) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto a = list.begin();
    auto b = list.rbegin();
    ++a;
    --b;

    EXPECT_TRUE(a == b);
    EXPECT_EQ(*a, 2);
}

// ---------- operator-> ----------

TEST(DoublyIteratorArrowTest, arrow_for_struct) {
    DoublyLinkedList<Point> list;

    list.push_back(Point{ 1, 2 });
    list.push_back(Point{ 3, 4 });

    auto it = list.begin();

    EXPECT_EQ(it->x, 1);
    EXPECT_EQ(it->y, 2);

    ++it;

    EXPECT_EQ(it->x, 3);
    EXPECT_EQ(it->y, 4);
}

TEST(DoublyIteratorArrowTest, arrow_modifies_element) {
    DoublyLinkedList<Point> list;

    list.push_back(Point{ 1, 2 });

    auto it = list.begin();
    it->x = 100;

    EXPECT_EQ(list.begin()->x, 100);
    EXPECT_EQ(list.begin()->y, 2);
}

TEST(DoublyIteratorArrowTest, arrow_for_string) {
    DoublyLinkedList<std::string> list;

    list.push_back("hello");
    list.push_back("world!");

    auto it = list.begin();

    EXPECT_EQ(it->size(), 5u);
    EXPECT_EQ((it + 1)->size(), 6u);
}

TEST(DoublyIteratorArrowTest, arrow_for_const_iterator) {
    DoublyLinkedList<Point> list;

    list.push_back(Point{ 5, 6 });

    const DoublyLinkedList<Point>& clist = list;
    auto it = clist.begin();

    EXPECT_EQ(it->x, 5);
    EXPECT_EQ(it->y, 6);
}

TEST(DoublyIteratorArrowTest, arrow_equals_star_address) {
    DoublyLinkedList<Point> list;

    list.push_back(Point{ 1, 2 });
    list.push_back(Point{ 3, 4 });

    auto it = list.begin() + 1;

    EXPECT_EQ(it.operator->(), &(*it));
}

// ---------- разные типы ----------

TEST(DoublyIteratorTest, works_with_strings) {
    DoublyLinkedList<std::string> list;

    list.push_back("a");
    list.push_back("b");
    list.push_back("c");

    std::string result;
    for (const auto& s : list) {
        result += s;
    }

    EXPECT_EQ(result, "abc");
}

TEST(DoublyIteratorTest, works_with_one_element) {
    DoublyLinkedList<int> list;
    list.push_back(42);

    auto it = list.begin();

    EXPECT_EQ(*it, 42);
    ++it;
    EXPECT_TRUE(it == list.end());
}

// ---------- итераторы и изменение списка ----------

TEST(DoublyIteratorTest, iterates_after_push_front_and_back) {
    DoublyLinkedList<int> list;

    list.push_back(2);
    list.push_front(1);
    list.push_back(3);

    int expected = 1;
    for (int x : list) {
        EXPECT_EQ(x, expected);
        expected++;
    }
    EXPECT_EQ(expected, 4);
}

TEST(DoublyIteratorTest, iterates_after_pop) {
    DoublyLinkedList<int> list;

    for (int i = 1; i <= 5; i++) {
        list.push_back(i);
    }

    list.pop_front();
    list.pop_back();

    int expected = 2;
    for (int x : list) {
        EXPECT_EQ(x, expected);
        expected++;
    }
    EXPECT_EQ(expected, 5);
}

TEST(DoublyIteratorTest, iterates_after_insert_and_erase) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(3);
    list.insert(2, 1);

    list.push_back(5);
    list.insert(4, 3);

    list.erase(static_cast<size_t>(0));

    int expected = 2;
    for (int x : list) {
        EXPECT_EQ(x, expected);
        expected++;
    }
    EXPECT_EQ(expected, 6);
}

TEST(DoublyIteratorTest, begin_equals_end_after_clearing_by_pop) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    list.pop_front();
    list.pop_front();

    EXPECT_TRUE(list.begin() == list.end());
    EXPECT_TRUE(list.rbegin() == list.rend());
}

TEST(DoublyIteratorTest, iterates_over_copy) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    DoublyLinkedList<int> copy(list);

    int expected = 1;
    for (int x : copy) {
        EXPECT_EQ(x, expected);
        expected++;
    }
    EXPECT_EQ(expected, 4);
}

TEST(DoublyIteratorTest, iterates_over_moved_list) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    DoublyLinkedList<int> moved(std::move(list));

    int sum = 0;
    for (int x : moved) {
        sum += x;
    }

    EXPECT_EQ(sum, 3);
    EXPECT_TRUE(list.begin() == list.end());
}

// ---------- исключения ----------

TEST(DoublyIteratorTest, increment_end_throws) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    EXPECT_THROW(++list.end(), std::out_of_range);
    EXPECT_THROW(list.end()++, std::out_of_range);
}

TEST(DoublyIteratorTest, decrement_end_throws) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    EXPECT_THROW(--list.end(), std::out_of_range);
    EXPECT_THROW(list.end()--, std::out_of_range);
}

TEST(DoublyIteratorTest, rend_is_not_movable) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    EXPECT_THROW(--list.rend(), std::out_of_range);
    EXPECT_THROW(list.rend()--, std::out_of_range);
    EXPECT_THROW(++list.rend(), std::out_of_range);
}

TEST(DoublyIteratorTest, decrement_begin_does_not_throw) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    EXPECT_NO_THROW(--list.begin());
    EXPECT_NO_THROW(list.begin()--);
}

TEST(DoublyIteratorTest, decrement_after_rend_throws) {
    DoublyLinkedList<int> list;
    list.push_back(10);

    auto it = list.begin();
    --it;

    EXPECT_THROW(--it, std::out_of_range);
}

TEST(DoublyIteratorTest, move_on_empty_list_throws) {
    DoublyLinkedList<int> list;

    EXPECT_THROW(++list.begin(), std::out_of_range);
    EXPECT_THROW(--list.begin(), std::out_of_range);
    EXPECT_THROW(--list.rbegin(), std::out_of_range);
}

TEST(DoublyIteratorTest, dereference_end_throws) {
    DoublyLinkedList<int> list;
    list.push_back(1);

    EXPECT_THROW(*list.end(), std::out_of_range);
    EXPECT_THROW(*list.rend(), std::out_of_range);
}

TEST(DoublyIteratorTest, dereference_begin_of_empty_throws) {
    DoublyLinkedList<int> list;

    EXPECT_THROW(*list.begin(), std::out_of_range);
    EXPECT_THROW(*list.rbegin(), std::out_of_range);
}

TEST(DoublyIteratorTest, dereference_const_end_throws) {
    DoublyLinkedList<int> list;
    list.push_back(1);

    const DoublyLinkedList<int>& clist = list;

    EXPECT_THROW(*clist.end(), std::out_of_range);
    EXPECT_THROW(*clist.rend(), std::out_of_range);
}

TEST(DoublyIteratorArrowTest, arrow_end_throws) {
    DoublyLinkedList<Point> list;
    list.push_back(Point{ 1, 2 });

    EXPECT_THROW(list.end().operator->(), std::out_of_range);
    EXPECT_THROW(list.rend().operator->(), std::out_of_range);
}

TEST(DoublyIteratorArrowTest, arrow_begin_of_empty_throws) {
    DoublyLinkedList<Point> list;

    EXPECT_THROW(list.begin().operator->(), std::out_of_range);
}

TEST(DoublyIteratorTest, plus_equal_to_end_does_not_throw) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();

    EXPECT_NO_THROW(it += 3);
    EXPECT_TRUE(it == list.end());
}

TEST(DoublyIteratorTest, plus_equal_beyond_end_throws) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();

    EXPECT_THROW(it += 4, std::out_of_range);
}

TEST(DoublyIteratorTest, plus_beyond_end_throws) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    EXPECT_THROW(list.begin() + 4, std::out_of_range);
    EXPECT_THROW(list.end() + 1, std::out_of_range);
}

TEST(DoublyIteratorTest, minus_equal_to_rend_does_not_throw) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.rbegin();

    EXPECT_NO_THROW(it -= 3);
    EXPECT_TRUE(it == list.rend());
}

TEST(DoublyIteratorTest, minus_equal_beyond_rend_throws) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.rbegin();

    EXPECT_THROW(it -= 4, std::out_of_range);
}

TEST(DoublyIteratorTest, minus_beyond_rend_throws) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    EXPECT_THROW(list.rbegin() - 4, std::out_of_range);
    EXPECT_THROW(list.end() - 1, std::out_of_range);
}

TEST(DoublyIteratorTest, negative_argument_throws) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.begin() + 1;

    EXPECT_THROW(it += -1, std::invalid_argument);
    EXPECT_THROW(it -= -1, std::invalid_argument);
    EXPECT_THROW(it + (-1), std::invalid_argument);
    EXPECT_THROW(it - (-1), std::invalid_argument);
}

TEST(DoublyIteratorTest, negative_argument_does_not_change_iterator) {
    DoublyLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);

    auto it = list.begin() + 1;

    EXPECT_THROW(it += -1, std::invalid_argument);
    EXPECT_EQ(*it, 2);

    EXPECT_THROW(it -= -1, std::invalid_argument);
    EXPECT_EQ(*it, 2);
}

#endif
