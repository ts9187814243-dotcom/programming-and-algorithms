#include <iostream>
#include <locale>
#include <limits>
using namespace std;
void max(int* a, int* b, int* result) {
    if (*a > *b) {
        *result = *a;
    }
    else {
        *result = *b;
    }
}
int main()
{
    setlocale(LC_ALL, "Russian");
    int x, y, result;
    cout << "Введите число х: ";
    cin >> x;
    while (cin.fail()) { //Пока вводятся неверные данные, цикл работает
        cout << "Введите корректное число: " << '\n';  //Вывод строки
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //Очистка буфера ввода
        cin >> x;  //Ввод переменной number
    }
    cout << "Введите число y: ";
    cin >> y;
    while (cin.fail()) { //Пока вводятся неверные данные, цикл работает
        cout << "Введите корректное число: " << '\n';  //Вывод строки
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //Очистка буфера ввода
        cin >> y;  //Ввод переменной number
    }
    max(&x, &y, &result);
    cout << "Наибольнее число: " << result << endl;
    return 0;
}


