#pragma once
#include<iostream>
#include <cstddef>
#include <initializer_list>

template<typename T>
class Vector{
    private:
        size_t capacity;
        size_t size;
        T* elements; 
    public:
        Vector();
        Vector(std::initializer_list<T> initList);
        Vector(const Vector& vec)= delete;
        Vector operator =(const Vector& vec)=delete;
        Vector(Vector&& vec);
        ~Vector();
        bool empty();
        void print();
        void push_back(const T& element);
        void pop_back();
        size_t getCapacity()const;
        const T& operator [](size_t index)const;
        size_t length()const;
        const T& at(size_t index)const;
        void resize(size_t neuSize);
        void erase(size_t index);
};

template<typename T>
std::ostream& operator<<(std::ostream& os, const Vector<T>& obj);
#include"vector.tpp"