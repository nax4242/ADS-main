// Copyright 2026 Danila Puzanov

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <utility>
#include <algorithm>
#include "../lib_matrix/vector.h"
#include "../tests/parameters.h"

#ifdef VECTOR_ITERATOR_TESTS

namespace {

bool is_const(int&) { return false; }
bool is_const(const int&) { return true; }

struct Point {
    int x;
    int y;
};

}  // namespace

TEST(VectorIteratorLoopTest, standart_for_cycle) {
    Vector<int> vec{ 1, 2, 3 };

    int expected = 1;

    for (auto it = vec.begin(); it != vec.end(); it++) {
        EXPECT_EQ(*it, expected);
        expected++;
    }
    EXPECT_EQ(expected, 4);
}

TEST(VectorIteratorLoopTest, range_based_for) {
    Vector<int> vec{ 10, 20, 30 };

    int sum = 0;

    for (int x : vec) {
        sum += x;
    }

    EXPECT_EQ(sum, 60);
}

TEST(VectorIteratorLoopTest, range_based_for_by_reference) {
    Vector<int> vec{ 1, 2, 3 };

    for (int& x : vec) {
        x *= 2;
    }

    EXPECT_EQ(vec[0], 2);
    EXPECT_EQ(vec[1], 4);
    EXPECT_EQ(vec[2], 6);
}

TEST(VectorIteratorLoopTest, multiply_in_cycle) {
    Vector<int> vec{ 1, 2, 3 };

    for (auto it = vec.begin(); it != vec.end(); it++) {
        *it *= 10;
    }

    auto it = vec.begin();

    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*(it + 1), 20);
    EXPECT_EQ(*(it + 2), 30);
}

TEST(VectorIteratorLoopTest, standart_for_cycle_for_const) {
    Vector<int> vec{ 5, 15 };

    const Vector<int>& cvec = vec;
    int sum = 0;

    for (auto it = cvec.begin(); it != cvec.end(); it++) {
        sum += *it;
    }

    EXPECT_EQ(sum, 20);
}

TEST(VectorIteratorLoopTest, range_based_for_for_const) {
    Vector<int> vec{ 5, 15, 25 };

    const Vector<int>& cvec = vec;
    int sum = 0;

    for (const int& x : cvec) {
        sum += x;
    }

    EXPECT_EQ(sum, 45);
}

TEST(VectorIteratorLoopTest, standart_for_cycle_for_empty) {
    Vector<int> empty_vec;

    int count = 0;
    for (auto it = empty_vec.begin(); it != empty_vec.end(); it++) {
        count++;
    }

    EXPECT_EQ(count, 0);
}

TEST(VectorIteratorLoopTest, range_based_for_for_empty) {
    Vector<int> empty_vec;

    int count = 0;
    for (int x : empty_vec) {
        (void)x;
        count++;
    }

    EXPECT_EQ(count, 0);
}

TEST(VectorIteratorLoopTest, reverse_for_cycle) {
    Vector<int> vec{ 1, 2, 3 };

    int expected = 3;

    for (auto it = vec.end(); it != vec.begin();) {
        it--;
        EXPECT_EQ(*it, expected);
        expected--;
    }
    EXPECT_EQ(expected, 0);
}

TEST(VectorIteratorLoopTest, reverse_for_cycle_for_const) {
    Vector<int> vec{ 5, 15 };

    const Vector<int>& cvec = vec;
    int sum = 0;

    for (auto it = cvec.end(); it != cvec.begin();) {
        --it;
        sum += *it;
    }

    EXPECT_EQ(sum, 20);
}

TEST(VectorIteratorLoopTest, minus_in_cycle) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.end();

    EXPECT_EQ(*(it - 1), 3);
    EXPECT_EQ(*(it - 2), 2);
    EXPECT_EQ(*(it - 3), 1);
}

TEST(VectorIteratorLoopTest, cbegin_cend) {
    Vector<int> vec{ 1, 2, 3 };

    int sum = 0;
    for (auto it = vec.cbegin(); it != vec.cend(); ++it) {
        sum += *it;
    }

    EXPECT_EQ(sum, 6);
}

TEST(VectorIteratorCircularTest, iterates_in_order_after_push_front) {
    Vector<int> vec;

    vec.push_front(3);
    vec.push_front(2);
    vec.push_front(1);

    int expected = 1;
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        EXPECT_EQ(*it, expected);
        expected++;
    }
    EXPECT_EQ(expected, 4);
}

TEST(VectorIteratorCircularTest, iterates_in_order_after_mixed_push) {
    Vector<int> vec;

    vec.push_back(3);
    vec.push_front(2);
    vec.push_back(4);
    vec.push_front(1);
    vec.push_back(5);

    int expected = 1;
    for (int x : vec) {
        EXPECT_EQ(x, expected);
        expected++;
    }
    EXPECT_EQ(expected, 6);
}

TEST(VectorIteratorCircularTest, iterates_in_order_after_pop_front) {
    Vector<int> vec{ 1, 2, 3, 4, 5 };

    vec.pop_front(2);
    vec.push_back(6);

    int expected = 3;
    for (int x : vec) {
        EXPECT_EQ(x, expected);
        expected++;
    }
    EXPECT_EQ(expected, 7);
}

TEST(VectorIteratorCircularTest, iterator_matches_operator_index) {
    Vector<int> vec;

    for (int i = 0; i < 10; i++) {
        vec.push_back(i);
        vec.push_front(-i);
    }

    size_t i = 0;
    for (auto it = vec.begin(); it != vec.end(); ++it, ++i) {
        EXPECT_EQ(*it, vec[i]);
    }
    EXPECT_EQ(i, vec.size());
}

TEST(VectorIteratorCircularTest, iterator_stays_valid_after_reallocation) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin() + 1;

    for (int i = 0; i < 20; i++) {
        vec.push_back(i);
    }

    EXPECT_EQ(*it, 2);
}

TEST(VectorIteratorConstructorTest, default_constructor) {
    Vector<int>::iterator a;
    Vector<int>::iterator b;

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST(VectorIteratorConstructorTest, default_constructor_for_const) {
    Vector<int>::const_iterator a;
    Vector<int>::const_iterator b;

    EXPECT_TRUE(a == b);
}

TEST(VectorIteratorConstructorTest, constructor_with_vector_and_pos) {
    Vector<int> vec{ 10, 20, 30 };

    Vector<int>::iterator it(&vec, 1);

    EXPECT_EQ(*it, 20);
}

TEST(VectorIteratorConstructorTest, constructor_with_pos_zero_is_begin) {
    Vector<int> vec{ 10, 20, 30 };

    Vector<int>::iterator it(&vec, 0);

    EXPECT_TRUE(it == vec.begin());
}

TEST(VectorIteratorConstructorTest, constructor_with_pos_size_is_end) {
    Vector<int> vec{ 10, 20, 30 };

    Vector<int>::iterator it(&vec, vec.size());

    EXPECT_TRUE(it == vec.end());
}

TEST(VectorIteratorConstructorTest, copy_constructor) {
    Vector<int> vec{ 1, 2, 3 };

    auto original = vec.begin() + 1;
    auto copy(original);

    EXPECT_TRUE(copy == original);
    EXPECT_EQ(*copy, 2);
}

TEST(VectorIteratorConstructorTest, copy_is_independent) {
    Vector<int> vec{ 1, 2, 3 };

    auto original = vec.begin();
    auto copy = original;
    ++copy;

    EXPECT_EQ(*original, 1);
    EXPECT_EQ(*copy, 2);
    EXPECT_TRUE(copy != original);
}

TEST(VectorIteratorConstructorTest, copy_assignment) {
    Vector<int> vec{ 1, 2, 3 };

    auto a = vec.begin();
    auto b = vec.end();

    b = a;

    EXPECT_TRUE(a == b);
    EXPECT_EQ(*b, 1);
}

TEST(VectorIteratorConstructorTest, self_assignment) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin() + 1;
    auto& ref = it;
    it = ref;

    EXPECT_EQ(*it, 2);
}

TEST(VectorIteratorTest, begin_equals_end_for_empty) {
    Vector<int> vec;

    EXPECT_TRUE(vec.begin() == vec.end());
}

TEST(VectorIteratorTest, begin_not_equals_end_for_nonempty) {
    Vector<int> vec{ 1 };

    EXPECT_TRUE(vec.begin() != vec.end());
}

TEST(VectorIteratorTest, begin_points_to_first) {
    Vector<int> vec{ 7, 8, 9 };

    EXPECT_EQ(*vec.begin(), 7);
}

TEST(VectorIteratorTest, end_minus_one_points_to_last) {
    Vector<int> vec{ 7, 8, 9 };

    EXPECT_EQ(*(vec.end() - 1), 9);
}

TEST(VectorIteratorTest, const_begin_end_for_empty) {
    const Vector<int> vec;

    EXPECT_TRUE(vec.begin() == vec.end());
}

TEST(VectorIteratorTest, begin_after_clear_like_ops) {
    Vector<int> vec{ 1, 2, 3 };

    vec.pop_back(3);

    EXPECT_TRUE(vec.begin() == vec.end());
}

TEST(VectorIteratorTest, const_iterator_is_const) {
    Vector<int> vec{ 10 };

    const Vector<int>& cvec = vec;

    EXPECT_FALSE(is_const(*vec.begin()));
    EXPECT_TRUE(is_const(*cvec.begin()));
    EXPECT_TRUE(is_const(*vec.cbegin()));
}

TEST(VectorIteratorTest, write_through_iterator_changes_vector) {
    Vector<int> vec{ 1, 2, 3 };

    *(vec.begin() + 1) = 100;

    EXPECT_EQ(vec[1], 100);
}

TEST(VectorIteratorTest, dereference_of_const_iterator_object) {
    Vector<int> vec{ 1, 2, 3 };

    const auto it = vec.begin();

    EXPECT_EQ(*it, 1);
    *it = 5;
    EXPECT_EQ(vec[0], 5);
}

TEST(VectorIteratorTest, prefix_increment_returns_new_value) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin();
    auto& ref = ++it;

    EXPECT_EQ(*ref, 2);
    EXPECT_EQ(&ref, &it);
}

TEST(VectorIteratorTest, postfix_increment_returns_old_value) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin();
    auto old = it++;

    EXPECT_EQ(*old, 1);
    EXPECT_EQ(*it, 2);
}

TEST(VectorIteratorTest, prefix_decrement_returns_new_value) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.end();
    auto& ref = --it;

    EXPECT_EQ(*ref, 3);
    EXPECT_EQ(&ref, &it);
}

TEST(VectorIteratorTest, postfix_decrement_returns_old_value) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin() + 2;
    auto old = it--;

    EXPECT_EQ(*old, 3);
    EXPECT_EQ(*it, 2);
}

TEST(VectorIteratorTest, increment_to_end) {
    Vector<int> vec{ 1, 2 };

    auto it = vec.begin();
    ++it;
    ++it;

    EXPECT_TRUE(it == vec.end());
}

TEST(VectorIteratorTest, plus_equal) {
    Vector<int> vec{ 1, 2, 3, 4 };

    auto it = vec.begin();
    it += 2;

    EXPECT_EQ(*it, 3);
}

TEST(VectorIteratorTest, plus_equal_returns_reference_to_self) {
    Vector<int> vec{ 1, 2, 3, 4 };

    auto it = vec.begin();
    auto& ref = (it += 1);

    EXPECT_EQ(&ref, &it);
}

TEST(VectorIteratorTest, minus_equal) {
    Vector<int> vec{ 1, 2, 3, 4 };

    auto it = vec.end();
    it -= 3;

    EXPECT_EQ(*it, 2);
}

TEST(VectorIteratorTest, minus_equal_returns_reference_to_self) {
    Vector<int> vec{ 1, 2, 3, 4 };

    auto it = vec.end();
    auto& ref = (it -= 1);

    EXPECT_EQ(&ref, &it);
}

TEST(VectorIteratorTest, plus_zero_and_minus_zero) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin() + 1;

    EXPECT_TRUE(it + 0 == it);
    EXPECT_TRUE(it - 0 == it);
}

TEST(VectorIteratorTest, plus_does_not_change_original) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin();
    auto shifted = it + 2;

    EXPECT_EQ(*it, 1);
    EXPECT_EQ(*shifted, 3);
}

TEST(VectorIteratorTest, minus_does_not_change_original) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.end();
    auto shifted = it - 2;

    EXPECT_TRUE(it == vec.end());
    EXPECT_EQ(*shifted, 2);
}

TEST(VectorIteratorTest, begin_plus_size_equals_end) {
    Vector<int> vec{ 1, 2, 3, 4, 5 };

    EXPECT_TRUE(vec.begin() + vec.size() == vec.end());
}

TEST(VectorIteratorTest, end_minus_size_equals_begin) {
    Vector<int> vec{ 1, 2, 3, 4, 5 };

    EXPECT_TRUE(vec.end() - vec.size() == vec.begin());
}

TEST(VectorIteratorTest, plus_then_minus_returns_back) {
    Vector<int> vec{ 1, 2, 3, 4, 5 };

    auto it = vec.begin() + 1;

    EXPECT_TRUE((it + 3) - 3 == it);
}

TEST(VectorIteratorTest, equal_iterators) {
    Vector<int> vec{ 1, 2, 3 };

    EXPECT_TRUE(vec.begin() == vec.begin());
    EXPECT_TRUE(vec.end() == vec.end());
    EXPECT_FALSE(vec.begin() != vec.begin());
}

TEST(VectorIteratorTest, not_equal_iterators) {
    Vector<int> vec{ 1, 2, 3 };

    EXPECT_TRUE(vec.begin() != vec.end());
    EXPECT_FALSE(vec.begin() == vec.end());
    EXPECT_TRUE(vec.begin() + 1 != vec.begin() + 2);
}

TEST(VectorIteratorTest, equal_after_moves) {
    Vector<int> vec{ 1, 2, 3 };

    auto a = vec.begin();
    auto b = vec.end();
    ++a;
    --b;
    ++a;

    EXPECT_TRUE(a == b);
    EXPECT_EQ(*a, 3);
}

TEST(VectorIteratorArrowTest, arrow_for_struct) {
    Vector<Point> vec{ { 1, 2 }, { 3, 4 } };

    auto it = vec.begin();

    EXPECT_EQ(it->x, 1);
    EXPECT_EQ(it->y, 2);

    ++it;

    EXPECT_EQ(it->x, 3);
    EXPECT_EQ(it->y, 4);
}

TEST(VectorIteratorArrowTest, arrow_modifies_element) {
    Vector<Point> vec{ { 1, 2 }, { 3, 4 } };

    auto it = vec.begin();
    it->x = 100;

    EXPECT_EQ(vec[0].x, 100);
    EXPECT_EQ(vec[0].y, 2);
}

TEST(VectorIteratorArrowTest, arrow_for_string) {
    Vector<std::string> vec{ "hello", "world!" };

    auto it = vec.begin();

    EXPECT_EQ(it->size(), 5u);
    EXPECT_EQ((it + 1)->size(), 6u);
}

TEST(VectorIteratorArrowTest, arrow_for_const_iterator) {
    Vector<Point> vec{ { 5, 6 } };

    const Vector<Point>& cvec = vec;
    auto it = cvec.begin();

    EXPECT_EQ(it->x, 5);
    EXPECT_EQ(it->y, 6);
}

TEST(VectorIteratorArrowTest, arrow_equals_star_address) {
    Vector<Point> vec{ { 1, 2 }, { 3, 4 } };

    auto it = vec.begin() + 1;

    EXPECT_EQ(it.operator->(), &(*it));
}

TEST(VectorIteratorTest, works_with_strings) {
    Vector<std::string> vec{ "a", "b", "c" };

    std::string result;
    for (const auto& s : vec) {
        result += s;
    }

    EXPECT_EQ(result, "abc");
}

TEST(VectorIteratorTest, works_with_doubles) {
    Vector<double> vec{ 1.5, 2.5, 3.0 };

    double sum = 0;
    for (double x : vec) {
        sum += x;
    }

    EXPECT_DOUBLE_EQ(sum, 7.0);
}

TEST(VectorIteratorTest, works_with_one_element) {
    Vector<int> vec{ 42 };

    auto it = vec.begin();

    EXPECT_EQ(*it, 42);
    ++it;
    EXPECT_TRUE(it == vec.end());
}

TEST(VectorIteratorTest, increment_end_throws) {
    Vector<int> vec{ 10 };

    EXPECT_THROW(++vec.end(), std::out_of_range);
    EXPECT_THROW(vec.end()++, std::out_of_range);
}

TEST(VectorIteratorTest, decrement_begin_throws) {
    Vector<int> vec{ 10 };

    EXPECT_THROW(--vec.begin(), std::out_of_range);
    EXPECT_THROW(vec.begin()--, std::out_of_range);
}

TEST(VectorIteratorTest, increment_end_of_empty_throws) {
    Vector<int> vec;

    EXPECT_THROW(++vec.end(), std::out_of_range);
    EXPECT_THROW(--vec.begin(), std::out_of_range);
}

TEST(VectorIteratorTest, plus_equal_out_of_range_throws) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin();

    EXPECT_THROW(it += 4, std::out_of_range);
}

TEST(VectorIteratorTest, plus_equal_to_end_does_not_throw) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin();

    EXPECT_NO_THROW(it += 3);
    EXPECT_TRUE(it == vec.end());
}

TEST(VectorIteratorTest, minus_equal_out_of_range_throws) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin() + 1;

    EXPECT_THROW(it -= 2, std::out_of_range);
}

TEST(VectorIteratorTest, minus_equal_to_begin_does_not_throw) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.end();

    EXPECT_NO_THROW(it -= 3);
    EXPECT_TRUE(it == vec.begin());
}

TEST(VectorIteratorTest, plus_out_of_range_throws) {
    Vector<int> vec{ 1, 2, 3 };

    EXPECT_THROW(vec.begin() + 4, std::out_of_range);
    EXPECT_THROW(vec.end() + 1, std::out_of_range);
}

TEST(VectorIteratorTest, minus_out_of_range_throws) {
    Vector<int> vec{ 1, 2, 3 };

    EXPECT_THROW(vec.end() - 4, std::out_of_range);
    EXPECT_THROW(vec.begin() - 1, std::out_of_range);
}

TEST(VectorIteratorTest, throwing_operation_does_not_change_iterator) {
    Vector<int> vec{ 1, 2, 3 };

    auto it = vec.begin() + 1;

    EXPECT_THROW(it += 10, std::out_of_range);
    EXPECT_EQ(*it, 2);

    EXPECT_THROW(it -= 10, std::out_of_range);
    EXPECT_EQ(*it, 2);
}

TEST(VectorIteratorTest, dereference_end_throws) {
    Vector<int> vec{ 1, 2, 3 };

    EXPECT_THROW(*vec.end(), std::out_of_range);
}

TEST(VectorIteratorTest, dereference_begin_of_empty_throws) {
    Vector<int> vec;

    EXPECT_THROW(*vec.begin(), std::out_of_range);
}

TEST(VectorIteratorTest, dereference_const_end_throws) {
    Vector<int> vec{ 1, 2, 3 };

    const Vector<int>& cvec = vec;

    EXPECT_THROW(*cvec.end(), std::out_of_range);
}

TEST(VectorIteratorArrowTest, arrow_end_throws) {
    Vector<Point> vec{ { 1, 2 } };

    EXPECT_THROW(vec.end().operator->(), std::out_of_range);
}

TEST(VectorIteratorArrowTest, arrow_begin_of_empty_throws) {
    Vector<Point> vec;

    EXPECT_THROW(vec.begin().operator->(), std::out_of_range);
}

#endif
