#pragma once

#include <algorithm>

template<typename T>
class myVector
{
private:
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

public:

    myVector() = default;
    
    myVector(size_t count) : size_(count), capacity_(count)
    {
        data_ = new T[capacity_];
    }
    
    myVector(size_t count, const T& value) : size_(count), capacity_(count)
    {
        data_ = new T[capacity_];

        for(size_t i = 0; i < size_; i++)
        {
            data_[i] = value;
        }
    }

    ~myVector() 
    {
        delete[] data_;
    }

    myVector(const myVector& other) : size_(other.size_), capacity_(other.capacity_) 
    {
        data_ = new T[capacity_];

        for(size_t i = 0; i < size_; i++) 
        {
            data_[i] = other.data_[i];
        }
    }

    myVector& operator=(const myVector& other) 
    {
        if (this != &other) 
        {
            delete[] data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            data_ = new T[capacity_];

            for (size_t i = 0; i < size_; i++) 
            {
                data_[i] = other.data_[i];
            }
        }
        return *this;
    }

    void push_back(const T& value) 
    {
        if (size_ >= capacity_) 
        {
            reallocate();
        }
        data_[size_++] = value;
    }
    
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    
    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

private:

    void reallocate() 
    {
        capacity_ = capacity_ == 0 ? 1 : capacity_ * 2;
        T* new_data = new T[capacity_];

        for(size_t i = 0; i < size_; i++) 
        {
            new_data[i] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
    }
};