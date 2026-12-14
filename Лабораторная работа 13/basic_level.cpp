#include <iostream>

using namespace std;
// Определение класса Fraction	 
class Fraction {
private:
	int numerator;  // числитель
	int denominator;  // знаменатель
public:
	// Установка значений полей
	void set(int numerator, int denominator) {
		this->numerator = numerator;
		this->denominator = denominator;
	}
	void print() {
		cout << "(" << numerator << ", " << denominator << ")" << endl;
	}
	// Возврат десятичного значения дроби
	double decimal() {
		return static_cast<double>(numerator) / denominator;
	}
};

int main() {
	// Создание объекта (экземпляра класса Fraction)
	Fraction p1;

	p1.set(120, 38);

	p1.print();

	cout << p1.decimal() << endl;

	return 0;
}
