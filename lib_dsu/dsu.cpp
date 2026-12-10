// Copyright 2026 Danila Puzanov
#include <stdexcept>
#include "../lib_dsu/dsu.h"

DSU::DSU(size_t size) : _size(size) {
    _parent = new size_t[size];
    for (size_t i = 0; i < size; i++) {
        _parent[i] = i;
    }

    _rank = new size_t[size]();
}

DSU::DSU(const DSU& other) : _size(other._size) {
    _parent = new size_t[_size];
    _rank = new size_t[_size];

    for (size_t i = 0; i < _size; i++) {
        _parent[i] = other._parent[i];
        _rank[i] = other._rank[i];
    }
}

DSU::DSU(DSU&& other) noexcept : 
    _parent(other._parent), _size(other._size), _rank(other._rank) {
    other._parent = nullptr;
    other._rank = nullptr;
    other._size = 0;
}

DSU& DSU::operator=(const DSU& other) {
    if (this == &other) {
        return *this;
    }

    delete[] _parent;
    delete[] _rank;

    _size = other._size;
    _parent = new size_t[_size];
    _rank = new size_t[_size];

    for (size_t i = 0; i < _size; i++) {
        _parent[i] = other._parent[i];
        _rank[i] = other._rank[i];
    }

    return *this;
}

DSU& DSU::operator=(DSU&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    delete[] _parent;
    delete[] _rank;

    _parent = other._parent;
    _size = other._size;
    _rank = other._rank;

    other._parent = nullptr;
    other._rank = nullptr;
    other._size = 0;

    return *this;
}

DSU::~DSU() {
    delete[]_parent;
    delete[]_rank;
}

size_t DSU::find(size_t logic_element) {
    if (logic_element > _size || logic_element == 0) {
        throw std::out_of_range("Element of dsu is out of range");
    }

    size_t real_element = logic_element - 1;

    if (real_element == _parent[real_element]) {
        return logic_element;
    }

    size_t parent = find(_parent[real_element] + 1);
    _parent[real_element] = parent - 1;

    return parent;
}

void DSU::union_of_sets(size_t first_element, size_t second_element) {
    if (first_element > _size || first_element == 0 ||
        second_element > _size || second_element == 0) {
        throw std::out_of_range("Elements of dsu is out of range");
    }

    size_t real_first_parent = find(first_element) - 1;
    size_t real_second_parent = find(second_element) - 1;

    if (real_first_parent == real_second_parent) {
        return;
    }

    if (_rank[real_first_parent] < _rank[real_second_parent]) {
        _parent[real_first_parent] = real_second_parent;
    } else if (_rank[real_first_parent] > _rank[real_second_parent]) {
        _parent[real_second_parent] = real_first_parent;
    } else {
        _parent[real_second_parent] = real_first_parent;
        _rank[real_first_parent]++;
    }
}
