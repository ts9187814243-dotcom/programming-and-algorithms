#include <iostream>
#include <cmath>

using namespace std;

class SparseVector {
private:
    int size; // Размерность вектора
    int count;  // Количество ненулевых элементов
    int* indices; // Динамический массив индексов ненулевых элементов
    double* values; // Динамический массив значений ненулевых элементов
public:
    // Конструктор по умолчанию
    SparseVector() : size(0), count(0), indices(nullptr), values(nullptr) {
        cout << "SparseVector() вызван\n";
    }

    // Параметризованный конструктор 
    explicit SparseVector(int n) : size(n), count(0), indices(nullptr), values(nullptr) {
        if (size < 0) {
            cout << "Ошибка: размерность < 0, установлено 0\n";
            size = 0;
        }
        cout << "SparseVector(" << size << ") вызван\n";
    }

    // Конструктор для заполнения из готовых массивов индексов и значений
    SparseVector(int n, int k, const int* idxArr, const double* valArr)
        : size(0), count(0), indices(nullptr), values(nullptr) {
        if (n < 0 || k < 0) {
            cout << "Ошибка: некорректные параметры конструктора\n";
            return;
        }
        size = n;
        count = k;
        if (count > 0) {
            indices = new int[count];
            values = new double[count];
            for (int i = 0; i < count; ++i) {
                indices[i] = idxArr[i];
                values[i] = valArr[i];
            }
        }
        cout << "SparseVector(n, k, ...) вызван\n";
    }

    // Конструктор копирования (глубокая копия динамических массивов)
    SparseVector(const SparseVector& other)
        : size(other.size), count(other.count), indices(nullptr), values(nullptr) {
        if (count > 0) {
            indices = new int[count];
            values = new double[count];
            for (int i = 0; i < count; ++i) {
                indices[i] = other.indices[i];
                values[i] = other.values[i];
            }
        }
         cout << "SparseVector(const SparseVector&) вызван (копия)\n";
    }

    // Деструктор (освобождает память через delete[])
    ~SparseVector() {
        cout << "~SparseVector() вызван (size=" << size << ", count=" << count << ")\n";
        delete[] indices;
        delete[] values;
    }

    // Скалярное произведение двух векторов
    double dot(const SparseVector& other) const {
        if (size != other.size) {
            cout << "Ошибка: разные размерности векторов\n";
            return 1;
        }
        double sum = 0.0;
        for (int i = 0; i < count; ++i) {
            for (int j = 0; j < other.count; ++j) {
                if (indices[i] == other.indices[j]) {
                    sum += values[i] * other.values[j];
                }
            }
        }
        return sum;
    }
    // Евклидова норма вектора
    double norm() const {
        double sumSq = 0.0;
        for (int i = 0; i < count; ++i) {
            sumSq += values[i] * values[i];
        }
        return sqrt(sumSq);
    }

    // Вывод ненулевых элементов
    void print() const {
        cout << "Вектор (size=" << size << ", ненулевых=" << count << "): ";
        for (int i = 0; i < count; ++i) {
            cout << "(" << indices[i] << ": " << values[i] << ") ";
        }
        cout << "\n";
    }
};

// Демонстрация вызова конструктора копирования при передаче по значению
void showNormByValue(SparseVector v) {
    cout << "Норма копии внутри функции: " << v.norm() << "\n";
}

// Демонстрация вызова конструктора копирования при возврате по значению
SparseVector makeVector() {
    int idx[2] = { 0, 2 };
    double val[2] = { 3.0, 4.0 };
    SparseVector temp(5, 2, idx, val);
    return temp;
}

int main() {
    setlocale(LC_ALL, "Russian");
    SparseVector v0;
    SparseVector vEmpty(5);

    int idx1[2] = { 1, 3 };
    double val1[2] = { 2.0, -4.0 };
    SparseVector v1(5, 2, idx1, val1);

    int idx2[2] = { 1, 4 };
    double val2[2] = { 3.0, 5.0 };
    SparseVector v2(5, 2, idx2, val2);

    v1.print();
    v2.print();
    // Копирование и проверка независимости данных
    SparseVector v1Copy = v1;
    v1Copy.print();

    // Передача и возврат по значению
    showNormByValue(v1);
    SparseVector v3 = makeVector();
    v3.print();

    // Вычисление dot() и norm()
    cout << "Скалярное произведение v1 * v2 = " << v1.dot(v2) << "\n";
    cout << "Норма v3 = " << v3.norm() << "\n";

    cout << "Конец main:\n";
    return 0;
}
