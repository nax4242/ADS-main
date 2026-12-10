#pragma once

// Copyright 2026 Danila Puzanov

//  elements is [1, size]
class DSU {
    size_t* _parent;
    size_t _size;
    size_t* _rank;

 public:
    explicit DSU(size_t size = 1);
    DSU(const DSU& other);
    DSU(DSU&& other) noexcept;

    DSU& operator=(const DSU&);
    DSU& operator=(DSU&&) noexcept;

    ~DSU();

    size_t find(size_t element);
    void union_of_sets(size_t first_element, size_t second_element);
};
