#include <iostream>
#include <locale>
using namespace std;

void shiftRight(int* arr, int size) {
    int last = arr[size - 1]; // Сохраняем последний элемент

    for (int i = size - 1; i > 0; i--) {
        *(arr + i) = *(arr + i - 1); // Сдвигаем элементы вправо
    }

    *arr = last; // Переносим последний элемент в начало
}

int main()
{
    setlocale(LC_ALL, "Russian");

    const int size = 10;
    int arr[size] = { 1, 2, 3, 4, 5 };

    shiftRight(arr, size);

    // Вывод массива
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
