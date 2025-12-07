#pragma once

#include <string>
#include <cstddef> // size_t

class MyArray
{
public:
    // Конструктор (по умолчанию 8 элементов)
    explicit MyArray(std::size_t cap = 8);

    // Деструктор
    ~MyArray();

    // Запрещаем копирование (если хочешь – можно потом реализовать Rule of 3/5)
    MyArray(const MyArray &) = delete;
    MyArray &operator=(const MyArray &) = delete;

    // Базовые операции
    void push_back(const std::string &val);
    void insert(std::size_t idx, const std::string &val);
    void remove(std::size_t idx);

    std::string &at(std::size_t idx);
    const std::string &at(std::size_t idx) const;

    void set(std::size_t idx, const std::string &val);

    // Операторы индексации
    std::string &operator[](std::size_t idx);             // без проверки
    const std::string &operator[](std::size_t idx) const; // без проверки

    // Вспомогательные методы
    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;

    void print() const;
    void resize(std::size_t newcap);

    // Сериализация в текст
    std::string serialize() const;
    void deserialize(const std::string &s);

private:
    std::string *data_;    // указатель на динамический массив строк
    std::size_t capacity_; // вместимость
    std::size_t length_;   // текущее количество элементов
};
