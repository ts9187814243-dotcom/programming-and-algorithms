#include <iostream>
#include <random>
#include <limits>
using namespace std;
int main()
{
    setlocale(LC_ALL, "Russian");
    int size;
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
    // Вычисление произведения с проверкой на ноль
    long long product = 1;
    bool hasZero = false;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 0) {
            hasZero = true;
            break;
        }
        product *= arr[i];
    }
    if (hasZero)
        cout << "Произведение элементов равно: 0" << endl;
    else
        cout << "Произведение элементов равно: " << product << endl;
    // Освобождаем память (delete[], так как выделяли через new[])
    delete[] arr;
    arr = nullptr;
    return 0;
}
