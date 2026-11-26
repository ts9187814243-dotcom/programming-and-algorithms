#include <iostream>
#include <random>
#include <limits>
using namespace std;
// Удаляет все вхождения value; возвращает количество удалённых
int removeAll(int*& arr, int& size, int value) {
    // 1. Считаем вхождения
    int k = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) k++;
    }
    if (k == 0) return 0;

    int newSize = size - k;

    // Все элементы удалены: освобождаем память, массива больше нет
    if (newSize == 0) {
        delete[] arr;
        arr = nullptr;
        size = 0;
        return k;
    }

    // 2. Выделяем новый массив меньшего размера
    int* newArr = new int[newSize];

    // 3. Копируем только элементы, не равные value
    int j = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] != value) {
            newArr[j++] = arr[i];
        }
    }

    // 4. Освобождаем старый массив и перенаправляем указатель
    delete[] arr;
    arr = newArr;
    size = newSize;
    return k;
}
int main()
{
    setlocale(LC_ALL, "Russian");
    int size;
    int count;
    cout << "Введите размер массива: ";
    cin >> size;
    while (cin.fail() || size <= 0) {
        cout << "Размер не может быть нулевым или отрицательным!" << '\n';
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите размер массива: ";
        cin >> size;
    }
    // Выделяем динамический массив из size элементов
    int* arr = new int[size];
    // Заполнение случайными числами от -100 до 100
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(-100, 100);
    for (int i = 0; i < size; i++) {
        arr[i] = dis(gen);
    }
    // Вывод массива
    cout << "Массив: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    cout << "Введите число, которое хотите удалить: ";
    cin >> count;
    while (cin.fail()) {
        cout << "Размер не может быть нулевым или отрицательным!" << '\n';
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите размер массива: ";
        cin >> count;
    }
    removeAll(arr, size, count);
    cout << "Конечный массив: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    // Освобождаем память (arr уже указывает на новый блок после removeAll)
    delete[] arr;
    arr = nullptr;
    return 0;
}
