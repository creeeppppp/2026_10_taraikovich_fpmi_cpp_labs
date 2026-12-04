#pragma once
#include <iostream>
#include <initializer_list>
#include <algorithm>
#include <stdexcept>

class Vector {
private:
    size_t size_ = 0u;
    size_t capacity_ = 0u;
    int* data_ = nullptr;

public:
    Vector() = default;
    Vector(size_t size);
    Vector(std::initializer_list<int>);
    Vector(const Vector& other);
    ~Vector();

    Vector& operator=(const Vector& other);
    const int& operator[](size_t index) const;
    int& operator[](size_t index);

    int& At(size_t index);
    const int& At(size_t index) const;
    void Swap(Vector& other);
    size_t Size() const;
    size_t Capacity() const;
    void PushBack(int el);
    void PopBack();
    void Clear();
    void Reserve(size_t new_capacity);
};
std::ostream& operator<<(std::ostream& os, const Vector& v);