#include <iostream>
#include "ArrayCustom.h"

//Основна ідея: arr - масив динамічний, size - логічний розмір(кількість елементів), capacity - фізичний рзмір(виділена пам'ять)

int main() {

    ArrayCustom arr(5);

    // заповнення
    std::cout << "Fill array with 10:\n";
    arr.fill(10);
    arr.show();

    // зміна елементів
    std::cout << "\nModify some elements:\n";
    arr.set(1, 5);
    arr.set(3, 99);
    arr.show();

    // pushBack (розширення)
    std::cout << "\nPushBack operations:\n";
    arr.pushBack(7);
    arr.pushBack(8);
    arr.show();

    // popBack 
    std::cout << "\nPopBack operation:\n";
    arr.popBack();
    arr.show();

    // сортування
    std::cout << "\nSorted array:\n";
    arr.sort();
    arr.show();

    // min / max
    std::cout << "\nMin and Max:\n";
    std::cout << "Min: " << arr.findMin() << std::endl;
    std::cout << "Max: " << arr.findMax() << std::endl;

    // resize (збільшення)
    std::cout << "\nResize to 10:\n";
    arr.resize(10);
    arr.show();

    // resize (зменшення)
    std::cout << "\nResize to 3:\n";
    arr.resize(3);
    arr.show();

    // инфо про масив
    std::cout << "\nSize: " << arr.getSize() << std::endl;
    std::cout << "Capacity: " << arr.getCapacity() << std::endl;

    return 0;
}