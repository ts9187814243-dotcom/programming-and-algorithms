#include <iostream>
#include <vector>
#include <cmath> // только для sqrt()
using namespace std;

class Statistics {
private:
    vector<double> data; // динамический массив чисел

public:
    // Добавление числа в массив
    void add(double value) {
        data.push_back(value);
    }

    // Среднее арифметическое
    double getAverage() const {
        if (data.empty()) return 0.0;
        double sum = 0;
        for (double x : data) {
            sum += x;
        }
        return sum / data.size();
    }

    // Медиана: сортируем копию массива и берём середину
    double getMedian() const {
        if (data.empty()) return 0.0;

        int n = static_cast<int>(data.size());
        vector<double> temp = data; // копия для сортировки

        // сортировка 
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - i - 1; ++j) {
                if (temp[j] > temp[j + 1]) {
                    double t = temp[j];
                    temp[j] = temp[j + 1];
                    temp[j + 1] = t;
                }
            }
        }

        if (n % 2 == 1) {
            return temp[n / 2];
        } else {
            return (temp[n / 2 - 1] + temp[n / 2]) / 2.0;
        }
    }

    // Мода: считаем частоту каждого значения вложенными циклами
    double getMode() const {
        if (data.empty()) return 0.0;
        if (data.size() == 1) return data[0];

        double mode_val = data[0];
        int max_count = 1;

        for (int i = 0; i < static_cast<int>(data.size()); ++i) {
            int count = 1;
            for (int j = i + 1; j < static_cast<int>(data.size()); ++j) {
                if (data[i] == data[j]) {
                    ++count;
                }
            }
            if (count > max_count) {
                max_count = count;
                mode_val = data[i];
            }
        }
        return mode_val;
    }

    // Дисперсия
    double getVariance() const {
        if (data.size() < 2) return 0.0;
        double mean = getAverage();
        double sum_sq_diff = 0;
        for (double x : data) {
            double diff = x - mean;
            sum_sq_diff += diff * diff;
        }
        return sum_sq_diff / data.size(); // генеральная совокупность
    }

    // Стандартное отклонение
    double getStdDev() const {
        return sqrt(getVariance());
    }

    // Печать всех элементов
    void print() const {
        cout << "Массив чисел: ";
        for (double x : data) {
            cout << x << ' ';
        }
        cout << endl;
    }
};

int main() {
    Statistics stats;

    // Заполнение данными
    stats.add(10);
    stats.add(20);
    stats.add(20);
    stats.add(30);
    stats.add(40);
    stats.add(50);

    stats.print();

    cout << "Среднее арифметическое: " << stats.getAverage() << endl;
    cout << "Медиана: " << stats.getMedian() << endl;
    cout << "Мода: " << stats.getMode() << endl;
    cout << "Дисперсия: " << stats.getVariance() << endl;
    cout << "Стандартное отклонение: " << stats.getStdDev() << endl;

    return 0;
}
