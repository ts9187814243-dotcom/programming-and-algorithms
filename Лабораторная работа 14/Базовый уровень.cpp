#include <iostream>

using namespace std;

// Определение класса Fraction (дробь) 
class Fraction {
private:
    int numerator;   // числитель
    int denominator; // знаменатель

public:
    // Конструктор по умолчанию
    Fraction() {
        numerator = 0;
        denominator = 1;
        cout << "Point(" << numerator << ", " << denominator << ") создан" << endl;
    }

    // Параметризованный конструктор
    Fraction(int numerator, int denominator) {
        this->numerator = numerator;
        this->denominator = denominator;
        cout << "Point(" << numerator << ", " << denominator << ") создан" << endl;
    }

    // Деструктор
    ~Fraction() {
        cout << "Point(" << numerator << ", " << denominator << ") уничтожен" << endl;
    }

    // Вывод дроби
    void print() {
        cout << "(" << numerator << ", " << denominator << ")" << endl;
    }

    // Возврат десятичного значения дроби
    double decimal() {
        return static_cast<double>(numerator) / denominator;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    // Вызов конструктора по умолчанию
    Fraction p1;

    // Вызов параметризованного конструктора
    Fraction p2(120, 38);

    p1.print();
    p2.print();

    cout << p2.decimal() << endl;
    return 0;
}
