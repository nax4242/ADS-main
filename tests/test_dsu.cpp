// Copyright 2026 Danila Puzanov

#include <gtest/gtest.h>
#include <utility>
#include "../lib_dsu/dsu.h"
#include "../tests/parameters.h"

#ifdef DSU_TESTS

TEST(ClassDsu, copy_constructor_copies_sets) {
    DSU source(4);
    source.union_of_sets(1, 2);

    DSU duplicate(source);

    EXPECT_EQ(source.find(2), duplicate.find(2));
    EXPECT_EQ(3, duplicate.find(3));
}

TEST(ClassDsu, copy_constructor_makes_deep_copy) {
    DSU source(4);
    DSU duplicate(source);

    duplicate.union_of_sets(1, 2);
    source.union_of_sets(3, 4);

    EXPECT_NE(source.find(1), source.find(2));
    EXPECT_NE(duplicate.find(3), duplicate.find(4));
}

TEST(ClassDsu, copy_assignment_works_with_different_sizes) {
    DSU source(5);
    source.union_of_sets(4, 5);
    DSU target(2);

    target = source;

    EXPECT_EQ(target.find(4), target.find(5));
    target.union_of_sets(1, 2);
    EXPECT_NE(source.find(1), source.find(2));
}

TEST(ClassDsu, copy_self_assignment_keeps_sets) {
    DSU dsu(3);
    dsu.union_of_sets(1, 2);
    DSU& ref = dsu;

    dsu = ref;

    EXPECT_EQ(dsu.find(1), dsu.find(2));
    EXPECT_EQ(3, dsu.find(3));
}

TEST(ClassDsu, move_constructor_transfers_sets) {
    DSU source(4);
    source.union_of_sets(1, 2);

    DSU moved(std::move(source));

    EXPECT_EQ(moved.find(1), moved.find(2));
    EXPECT_THROW(source.find(1), std::out_of_range);
}

TEST(ClassDsu, move_assignment_transfers_sets) {
    DSU source(5);
    source.union_of_sets(4, 5);
    DSU target(2);

    target = std::move(source);

    EXPECT_EQ(target.find(4), target.find(5));
    EXPECT_THROW(source.find(1), std::out_of_range);
}

TEST(ClassDsu, move_self_assignment_keeps_sets) {
    DSU dsu(3);
    dsu.union_of_sets(1, 2);
    DSU& ref = dsu;

    dsu = std::move(ref);

    EXPECT_EQ(dsu.find(1), dsu.find(2));
}

TEST(ClassDsu, can_create_dsu) {
    ASSERT_NO_THROW(DSU dsu(5));
}

TEST(ClassDsu, can_find_initial_elements) {
    DSU dsu(5);

    for (size_t i = 1; i <= 5; i++) {
        EXPECT_EQ(i, dsu.find(i));
    }
}

TEST(ClassDsu, throws_when_find_out_of_range) {
    DSU dsu(5);

    EXPECT_THROW(dsu.find(0), std::out_of_range);
    EXPECT_THROW(dsu.find(6), std::out_of_range);
}

TEST(ClassDsu, throws_when_union_out_of_range) {
    DSU dsu(5);

    EXPECT_THROW(dsu.union_of_sets(0, 2), std::out_of_range);
    EXPECT_THROW(dsu.union_of_sets(2, 0), std::out_of_range);
    EXPECT_THROW(dsu.union_of_sets(6, 2), std::out_of_range);
    EXPECT_THROW(dsu.union_of_sets(2, 6), std::out_of_range);
}

TEST(ClassDsu, can_union_two_elements) {
    DSU dsu(5);

    dsu.union_of_sets(1, 2);

    EXPECT_EQ(dsu.find(1), dsu.find(2));
    EXPECT_NE(dsu.find(1), dsu.find(3));
}

TEST(ClassDsu, union_is_transitive) {
    DSU dsu(5);

    dsu.union_of_sets(1, 2);
    dsu.union_of_sets(2, 3);
    dsu.union_of_sets(4, 5);

    EXPECT_EQ(dsu.find(1), dsu.find(2));
    EXPECT_EQ(dsu.find(2), dsu.find(3));
    EXPECT_EQ(dsu.find(1), dsu.find(3));

    EXPECT_EQ(dsu.find(4), dsu.find(5));
    EXPECT_NE(dsu.find(1), dsu.find(4));

    dsu.union_of_sets(3, 5);
    size_t common_root = dsu.find(1);
    for (size_t i = 1; i <= 5; i++) {
        EXPECT_EQ(common_root, dsu.find(i));
    }
}

TEST(ClassDsu, can_union_element_with_itself_and_same_set) {
    DSU dsu(4);

    ASSERT_NO_THROW(dsu.union_of_sets(2, 2));
    EXPECT_EQ(2, dsu.find(2));

    dsu.union_of_sets(1, 2);
    size_t root_before = dsu.find(1);

    ASSERT_NO_THROW(dsu.union_of_sets(1, 2));
    ASSERT_NO_THROW(dsu.union_of_sets(2, 1));
    EXPECT_EQ(root_before, dsu.find(1));
    EXPECT_EQ(root_before, dsu.find(2));
}

TEST(ClassDsu, union_by_rank_attaches_shorter_to_taller) {
    DSU dsu(4);

    dsu.union_of_sets(1, 2);
    size_t root_of_pair = dsu.find(1);

    dsu.union_of_sets(3, 1);

    EXPECT_EQ(root_of_pair, dsu.find(3));
    EXPECT_EQ(root_of_pair, dsu.find(1));
}

TEST(ClassDsu, equal_ranks_increase_rank_of_first_root) {
    DSU dsu(4);

    dsu.union_of_sets(1, 2);
    EXPECT_EQ(1, dsu.find(1));
    EXPECT_EQ(1, dsu.find(2));

    dsu.union_of_sets(3, 4);
    EXPECT_EQ(3, dsu.find(3));
    EXPECT_EQ(3, dsu.find(4));

    dsu.union_of_sets(2, 4);
    EXPECT_EQ(1, dsu.find(3));
    EXPECT_EQ(1, dsu.find(4));
}

#endif
