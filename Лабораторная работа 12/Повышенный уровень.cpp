#include <iostream>
#include <fstream>
#include <new>
using namespace std;

// Читает размер и элементы из файла, создаёт динамический массив.
// Возвращает true при успехе. При ошибке память не остаётся занятой.
bool readArray(const char* filename, int*& arr, int& size) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        return false;
    }

    // Читаем количество элементов
    if (!(fin >> size) || size <= 0) {
        cout << "Ошибка: в начале файла должно быть положительное число элементов!" << endl;
        size = 0;
        return false;
    }

    // Выделяем динамический массив (с проверкой успешности выделения)
    try {
        arr = new int[size];
    }
    catch (const bad_alloc&) {
        cout << "Ошибка: не удалось выделить память!" << endl;
        arr = nullptr;
        size = 0;
        return false;
    }

    // Читаем элементы
    for (int i = 0; i < size; i++) {
        if (!(fin >> arr[i])) {
            cout << "Ошибка: в файле меньше элементов, чем указано, или есть не число (элемент "
                 << i + 1 << ")!" << endl;
            delete[] arr;      // освобождаем память, т.к. массив не будет использоваться
            arr = nullptr;
            size = 0;
            return false;
        }
    }
    return true;
}

// Записывает размер и элементы массива в файл
bool writeArray(const char* filename, const int* arr, int size) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Ошибка: не удалось создать файл " << filename << endl;
        return false;
    }
    fout << size << endl;
    for (int i = 0; i < size; i++) {
        fout << arr[i] << " ";
    }
    fout << endl;
    return true;
}

// Вывод массива на экран
void printArray(const int* arr, int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Разворот массива на месте
void reverseArray(int* arr, int size) {
    for (int i = 0; i < size / 2; i++) {
        int tmp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = tmp;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int* arr = nullptr;
    int size = 0;

    // Чтение из файла и создание динамического массива
    if (!readArray("input.txt", arr, size)) {
        return 1;   // память уже освобождена внутри readArray
    }
    cout << "Прочитано элементов: " << size << endl;
    cout << "Исходный массив: ";
    printArray(arr, size);

    // Обработка массива
    reverseArray(arr, size);
    cout << "После обработки (разворот): ";
    printArray(arr, size);

    // Запись результата обратно в файл
    if (writeArray("output.txt", arr, size)) {
        cout << "Результат записан в output.txt" << endl;
    }

    // Освобождаем память (delete[], т.к. выделяли через new[])
    delete[] arr;
    arr = nullptr;

    return 0;
}
