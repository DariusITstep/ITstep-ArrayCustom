#include "ArrayCustom.h"
#include <iostream>
#include <cstdio>

const size_t force = 5;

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

ArrayCustom::ArrayCustom(ArrayCustom&& other) noexcept {
    arr = other.arr;
    size = other.size;
    capacity = other.capacity;

    other.arr = nullptr;
    other.size = 0;
    other.capacity = 0;
}

// destructor

ArrayCustom::~ArrayCustom() {
    delete[] arr;
}

void ArrayCustom::pushBack(long long value) {
    if (size == capacity) {
        size_t newCapacity = (capacity == 0) ? force : capacity + force; // optimization (new) add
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

ArrayCustom& ArrayCustom::operator=(const ArrayCustom& other) {
    if (this == &other) return *this;
    delete[] arr;
    copyFrom(other);

    return *this; 
}

ArrayCustom& ArrayCustom::operator=(ArrayCustom&& other) noexcept {
    if (this != &other) {
        delete[] arr;

        arr = other.arr;
        size = other.size;
        capacity = other.capacity;

        other.arr = nullptr;
        other.size = 0;
        other.capacity = 0;
    }
    return *this;
}

long long& ArrayCustom::operator[](size_t index) {
    if (index >= size) 
        throw std::out_of_range("index"); //компроміс, коли вивчемо try/catch допишу
    
    return arr[index];
}

void ArrayCustom::operator()(long long num) {
    if (size == 0) return;
    for (size_t i = 0; i < size; i++)
        arr[i] += num;
}

ArrayCustom::operator int() const {
    if (size == 0) return int(0);
    long long total = 0;
    for (size_t i = 0; i < size; i++)
        total += arr[i];

    return (int)total;
}

size_t ArrayCustom::countDigits(long long x) const {
    int count = 0;

    if (x == 0) return 1;
    if (x < 0) {
        count++;      
        x = -x;
    }
    while (x > 0) {
        count++;
        x /= 10;
    }
    return (size_t)count;
}

ArrayCustom::operator char* () const {
    if (size == 0) return nullptr;

    size_t len = 1; // '\0'

    for (size_t i = 0; i < size; i++) {
        len += countDigits(arr[i]);
        if (i != size - 1)
            len += 2; // ", "
    }

    char* result = new char[len];
    size_t pos = 0;

    for (size_t i = 0; i < size; i++) {
        pos += snprintf(result + pos, len - pos, "%lld", arr[i]);

        if (i != size - 1)
            pos += snprintf(result + pos, len - pos, ", ");
    }

    result[pos] = '\0';
    return result;
}

