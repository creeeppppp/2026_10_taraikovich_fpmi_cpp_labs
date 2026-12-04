#include "vector_impl.h"

Vector::Vector(size_t size) : size_(size), capacity_(size) {
    data_ = new int[size];
    for (size_t i = 0; i < size; i++) {
        data_[i] = 0;
    }
}
Vector::Vector(std::initializer_list<int> list)
    : size_(list.size()), capacity_(list.size()), data_(new int[size_]) {
    std::copy(list.begin(), list.end(), data_);
}
Vector::Vector(const Vector& other)
    : size_(other.size_), capacity_(other.capacity_), data_(new int[size_]) {
    std::copy(other.data_, other.data_ + other.size_, data_);
}
Vector::~Vector() {
    delete[] this->data_;
}

Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        delete[] this->data_;
        this->size_ = other.size_;
        this->data_ = new int[size_];
        this->capacity_ = other.capacity_;
        std::copy(other.data_, other.data_ + size_, data_);
    }
    return *this;
}
const int& Vector::operator[](const size_t index) const {
    return this->data_[index];
};
int& Vector::operator[](const size_t index) {
    return this->data_[index];
}

int& Vector::At(size_t index) {
    if (this->size_ > index) {
        return this->data_[index];
    } else {
        throw std::out_of_range("Index is out of range.");
    }
}
const int& Vector::At(size_t index) const {
    if (this->size_ > index) {
        return this->data_[index];
    } else {
        throw std::out_of_range("Index is out of range.");
    }
}
void Vector::Swap(Vector& other) {
    if (this != &other) {
        std::swap(other.size_, this->size_);
        std::swap(other.data_, this->data_);
        std::swap(other.capacity_, this->capacity_);
    }
}
size_t Vector::Size() const {
    return this->size_;
}
size_t Vector::Capacity() const {
    return this->capacity_;
}
void Vector::PushBack(int el) {
    if (this->size_ == this->capacity_) {
        size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
        int* new_data_ = new int[new_capacity];
        if (data_ != nullptr) {
            std::copy(this->data_, this->data_ + this->size_, new_data_);
            delete[] this->data_;
        }
        data_ = new_data_;
        capacity_ = new_capacity;
    }
    data_[size_] = el;
    size_++;
}
void Vector::PopBack() {
    if (size_ != 0) {
        size_--;
    } else {
        return;
    }
}
void Vector::Clear() {
    size_ = 0;
}
void Vector::Reserve(size_t new_capacity) {
    if (capacity_ < new_capacity) {
        int* new_data_ = new int[new_capacity];
        if (data_ != nullptr) {
            std::copy(this->data_, this->data_ + this->size_, new_data_);
            delete[] this->data_;
        }
        data_ = new_data_;
        capacity_ = new_capacity;
    }
}
std::ostream& operator<<(std::ostream& os, const Vector& v) {
    os << '[';
    for (size_t i = 0; i < v.Size(); i++) {
        os << v[i];
        if (i + 1 < v.Size()) {
            os << ',' << ' ';
        }
    }
    os << ']';
    return os;
}