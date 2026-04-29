#pragma once
#include <cstddef>

class ArrayCustom {

private:
    // filds
    long long* arr;
    size_t size;
    size_t capacity;

    // helpers
    void reallocate(size_t newCapacity);
    void copyFrom(const ArrayCustom& other);

public:
    // constructors / destructor
    ArrayCustom();
    explicit ArrayCustom(size_t size);
    ArrayCustom(const ArrayCustom& other);
    ~ArrayCustom();

    // basic operations
    void fill(long long value);
    void show() const;

    // element access 
    long long get(size_t index) const;
    void set(size_t index, long long value);

    // size control
    void resize(size_t newSize);
    size_t getSize() const;
    size_t getCapacity() const;

    // modifiers
    void pushBack(long long value);
    void popBack();

    // algorithms
    long long findMin() const;
    long long findMax() const;
    void sort();
};