#include <iostream>
using namespace std;

class Temperature {
private:
    double celsius; // храним значение только в одной шкале

public:
    // Установка значения в Цельсиях
    void setCelsius(double value) {
        this->celsius = value;
    }

    // Установка значения в Фаренгейтах с пересчетом в Цельсии
    void setFahrenheit(double fahrenheit) {
        this->celsius = (fahrenheit - 32) / 1.8;
    }

    // Получение значений
    double getCelsius() { return celsius; }
    double getFahrenheit() { return celsius * 1.8 + 32; }

    // Вывод на экран
    void print() {
        cout << "Температура по Цельсию: " << celsius << endl;
        cout << "Температура по Фаренгейту: " << getFahrenheit() << endl;
    }
};

int main() {
    Temperature p1;

    p1.setCelsius(275); // устанавливаем значение
    p1.print();         // выводим обе шкалы

    return 0;
}
