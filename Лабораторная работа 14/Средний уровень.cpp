#include <iostream>

using namespace std;

class Array {
private:
    int* data;   // указатель на динамический массив
    int size;    // размер массива

public:
    // Конструктор по умолчанию: пустой массив
    Array() : data(nullptr), size(0) {
        cout << "Array() вызван: size = " << size << endl;
    }

    // Параметризованный конструктор: массив из n элементов,
    // заполняем квадратами индексов (0, 1, 4, 9, ...)
    Array(int n) : data(nullptr), size(n) {
        if (size < 0) {
            size = 0;
        }
        if (size > 0) {
            data = new int[size];
            for (int i = 0; i < size; i++) {
                data[i] = i * i;
            }
        }
        cout << "Array(int) вызван: size = " << size << endl;
    }

    // Конструктор копирования: глубокое копирование
    Array(const Array& other) : data(nullptr), size(other.size) {
        if (size > 0) {
            data = new int[size];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        cout << "Array(const Array&) вызван: копия size = " << size << endl;
    }

    // Деструктор: освобождаем память
    ~Array() {
        cout << "~Array() вызван: size = " << size
            << ", адрес data = " << (void*)data << endl;
        delete[] data;
    }

    // Доступ к элементу
    int get(int index) const {
        if (index >= 0 && index < size) {
            return data[index];
        }
        return 0;
    }

    void set(int index, int value) {
        if (index >= 0 && index < size) {
            data[index] = value;
        }
    }

    int getSize() const {
        return size;
    }

    // Вывод массива
    void print() const {
        cout << "[";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) {
                cout << ", ";
            }
        }
        cout << "] (size = " << size << ")" << endl;
    }
};

// Передача по значению: здесь сработает конструктор копирования
void printArray(Array a) {
    cout << "  printArray получил: ";
    a.print();
}

// Возврат из функции по значению
Array makeArray(int n) {
    Array local(n);
    return local;
}

int main() {
    setlocale(LC_ALL, "Russian");

    Array a1;

    Array a2(5);
    a2.print();

    Array a3 = a2;
    a3.print();

    // Проверка глубокой копии: меняем a3, a2 не меняется
    a3.set(0, 100);
    cout << "после a3.set(0, 100):" << endl;
    cout << "  a3: ";
    a3.print();
    cout << "  a2: ";
    a2.print();

    printArray(a2);

    Array a4 = makeArray(3);
    a4.print();

    return 0;
}
