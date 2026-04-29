#include "ArrayCustom.h"
#include <iostream>

// helpers

void ArrayCustom::copyFrom(const ArrayCustom& other) {
    size = other.size;
    capacity = other.capacity;

    if (capacity > 0) {
        arr = new long long[capacity];

        for (size_t i = 0; i < size; i++) {
            arr[i] = other.arr[i];
        }
    }
    else {
        arr = nullptr;
    }
}

void ArrayCustom::reallocate(size_t newCapacity) {
    long long* buffer = new long long[newCapacity];
    for (size_t i = 0; i < size; i++) {
        buffer[i] = arr[i];
    }
    delete[] arr;
    arr = buffer;
    capacity = newCapacity;
}

// constructors

ArrayCustom::ArrayCustom() : ArrayCustom(0) {}

ArrayCustom::ArrayCustom(size_t size) {
    this->size = size;
    this->capacity = size;

    if (size > 0) {
        arr = new long long[capacity];
    }
    else {
        arr = nullptr;
    }
}

ArrayCustom::ArrayCustom(const ArrayCustom& other) {
    arr = nullptr;
    size = 0;
    capacity = 0;
    copyFrom(other);
}

// destructor

ArrayCustom::~ArrayCustom() {
    delete[] arr;
}

void ArrayCustom::pushBack(long long value) {
    if (size == capacity) {
        size_t newCapacity = (capacity == 0) ? 1 : capacity * 2; // optimization (new) add
        reallocate(newCapacity);
    }
    arr[size] = value;
    size++;
}

void ArrayCustom::popBack() {
    if (size == 0) return;
    size--;
}

void ArrayCustom::resize(size_t newSize) {
    if (newSize > capacity) {
        reallocate(newSize);
    }
    if (newSize > size) {
        for (size_t i = size; i < newSize; i++) {
            arr[i] = 0;
        }
    }
    size = newSize;
}

void ArrayCustom::fill(long long value) {
    for (size_t i = 0; i < size; i++) {
        arr[i] = value;
    }
}

void ArrayCustom::show() const {
    if (size == 0) {
        std::cout << "\nArray is empty!" << std::endl;
        return;
    }
    std::cout << "\nCurrent array:\n";
    for (size_t i = 0; i < size; i++) {

        if (i % 10 == 0 && i != 0)
            std::cout << std::endl;
        std::cout << "[" << i << "] = " << arr[i] << "   ";
    }
    std::cout << std::endl;
}

long long ArrayCustom::findMin() const {
    if (size == 0) return 0;
    
    long long minVal = arr[0];
    for (size_t i = 0; i < size; i++)
        if (minVal > arr[i]) minVal = arr[i];
    return minVal;
}

long long ArrayCustom::findMax() const {
    if (size == 0) return 0;
    
    long long maxVal = arr[0];
    for (size_t i = 0; i < size; i++)
        if (maxVal < arr[i]) maxVal = arr[i];
    return maxVal;
}

void ArrayCustom::sort() {
    for (size_t i = 0; i < size - 1; i++) {
        size_t minIndex = i;
        for (size_t j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }        
        if (minIndex != i) {
            long long temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}

size_t ArrayCustom::getSize() const {
    return size;
}
size_t ArrayCustom::getCapacity() const {
    return capacity;
}

long long ArrayCustom::get(size_t index) const {
    if (index >= size) return 0;
    return arr[index];
}

void ArrayCustom::set(size_t index, long long value) {
    if (index >= size) return;
    arr[index] = value;
}





