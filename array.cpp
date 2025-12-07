#include "array.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

MyArray::MyArray(std::size_t cap)
    : data_(nullptr),
      capacity_(cap),
      length_(0)
{
    if (capacity_ == 0)
    {
        capacity_ = 1; // чтобы не было new[0]
    }
    data_ = new std::string[capacity_];
}

MyArray::~MyArray()
{
    delete[] data_;
}

void MyArray::push_back(const std::string &val)
{
    if (length_ == capacity_)
    {
        resize(capacity_ * 2);
    }
    data_[length_++] = val;
}

void MyArray::insert(std::size_t idx, const std::string &val)
{
    if (idx > length_)
    {
        throw std::out_of_range("MyArray::insert: index out of range");
    }
    if (length_ == capacity_)
    {
        resize(capacity_ * 2);
    }
    // сдвиг вправо
    for (std::size_t i = length_; i > idx; --i)
    {
        data_[i] = data_[i - 1];
    }
    data_[idx] = val;
    ++length_;
}

void MyArray::remove(std::size_t idx)
{
    if (idx >= length_)
    {
        throw std::out_of_range("MyArray::remove: index out of range");
    }
    for (std::size_t i = idx; i + 1 < length_; ++i)
    {
        data_[i] = data_[i + 1];
    }
    --length_;
}

std::string &MyArray::at(std::size_t idx)
{
    if (idx >= length_)
    {
        throw std::out_of_range("MyArray::at: index out of range");
    }
    return data_[idx];
}

const std::string &MyArray::at(std::size_t idx) const
{
    if (idx >= length_)
    {
        throw std::out_of_range("MyArray::at: index out of range");
    }
    return data_[idx];
}

void MyArray::set(std::size_t idx, const std::string &val)
{
    if (idx >= length_)
    {
        throw std::out_of_range("MyArray::set: index out of range");
    }
    data_[idx] = val;
}

// оператор индексации без проверки (как у std::vector)
std::string &MyArray::operator[](std::size_t idx)
{
    return data_[idx];
}

const std::string &MyArray::operator[](std::size_t idx) const
{
    return data_[idx];
}

std::size_t MyArray::size() const
{
    return length_;
}

std::size_t MyArray::capacity() const
{
    return capacity_;
}

bool MyArray::empty() const
{
    return length_ == 0;
}

void MyArray::resize(std::size_t newcap)
{
    if (newcap == 0)
    {
        newcap = 1;
    }

    if (newcap < length_)
    {
        // обрежем логическую длину, если кто-то уменьшил capacity
        length_ = newcap;
    }

    std::string *nd = new std::string[newcap];
    for (std::size_t i = 0; i < length_; ++i)
    {
        nd[i] = data_[i];
    }

    delete[] data_;
    data_ = nd;
    capacity_ = newcap;
}

void MyArray::print() const
{
    std::cout << "[";
    for (std::size_t i = 0; i < length_; ++i)
    {
        std::cout << data_[i];
        if (i + 1 < length_)
        {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
}

std::string MyArray::serialize() const
{
    std::ostringstream oss;
    oss << length_ << "\n";
    for (std::size_t i = 0; i < length_; ++i)
    {
        oss << data_[i] << "\n";
    }
    return oss.str();
}

void MyArray::deserialize(const std::string &s)
{
    std::istringstream iss(s);
    std::size_t new_length = 0;

    if (!(iss >> new_length))
    {
        throw std::runtime_error("MyArray::deserialize: cannot read length");
    }

    // здесь после числа стоит один символ '\n' — просто его игнорируем
    iss.ignore(1, '\n');

    if (new_length > capacity_)
    {
        resize(new_length);
    }

    length_ = new_length;
    for (std::size_t i = 0; i < length_; ++i)
    {
        if (!std::getline(iss, data_[i]))
        {
            throw std::runtime_error("MyArray::deserialize: not enough lines");
        }
    }
}
