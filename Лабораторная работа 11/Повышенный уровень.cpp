#include <iostream>
#include <locale>
using namespace std;

// Функция выделения памяти для массива
void createArray(int** arr, int size) {
    if (arr == nullptr || size <= 0) {
        return;
    }
    // Выделяем память и записываем адрес в указатель из main()
    *arr = new int[size];

    // Заполняем массив
    for (int i = 0; i < size; i++) {
        *(*arr + i) = i + 1;
    }
}
int main()
{
    setlocale(LC_ALL, "Russian");

    int* arr = nullptr;
    const int size = 5;

    // Передаём адрес указателя
    createArray(&arr, size);

    // Выводим созданный массив
    cout << "Массив: ";
    for (int i = 0; i < size; i++) {
        cout << *(arr + i) << " ";
    }
    // Освобождаем выделенную память
    delete[] arr;
    return 0;
}
