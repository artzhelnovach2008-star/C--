#include <iostream>
#include <iomanip> // для setw и setfill (формат 05 вместо 5)

using namespace std;

class Time {
private:
    int hours;
    int minutes;
    int seconds;

    // 1. Приватный метод нормализации:
    // переводит лишние секунды в минуты, лишние минуты в часы;
    // при отрицательном времени обнуляет объект (00:00:00).
    void normalize() {
        // Переводим всё в общее количество секунд
        long long totalSeconds = static_cast<long long>(hours) * 3600 +
                                 static_cast<long long>(minutes) * 60 +
                                 seconds;

        // Если время стало отрицательным — обнуляем
        if (totalSeconds < 0) {
            hours = 0;
            minutes = 0;
            seconds = 0;
            return;
        }

        // Раскладываем обратно на часы, минуты и секунды
        hours = static_cast<int>(totalSeconds / 3600);
        int remainder = static_cast<int>(totalSeconds % 3600);
        minutes = remainder / 60;
        seconds = remainder % 60;
    }

public:
    // Конструктор (по умолчанию 00:00:00)
    Time(int h = 0, int m = 0, int s = 0)
        : hours(h), minutes(m), seconds(s) {
        normalize();
    }

    // 3a. Сложение двух объектов Time: Time t3 = t1 + t2;[cite: 4]
    Time operator+(const Time& other) const {
        return Time(hours + other.hours,
                    minutes + other.minutes,
                    seconds + other.seconds);
    }

    // 3b. Вычитание двух объектов Time: если левый меньше — обнуляем[cite: 4]
    Time operator-(const Time& other) const {
        return Time(hours - other.hours,
                    minutes - other.minutes,
                    seconds - other.seconds);
    }

    // Дружественные операторы ввода/вывода[cite: 4]
    friend ostream& operator<<(ostream& out, const Time& t);
    friend istream& operator>>(istream& in, Time& t);
};

// 2a. Вывод в формате HH:MM:SS (например, 01:05:09)[cite: 4]
ostream& operator<<(ostream& out, const Time& t) {
    out << setfill('0') << setw(2) << t.hours << ':'
        << setfill('0') << setw(2) << t.minutes << ':'
        << setfill('0') << setw(2) << t.seconds;
    return out;
}

// 2b. Ввод трех чисел через пробел или двоеточие (например: "1 20 30" или "1:20:30")[cite: 4]
istream& operator>>(istream& in, Time& t) {
    int h = 0, m = 0, s = 0;
    char sep1 = '\0', sep2 = '\0';

    if (!(in >> h)) {
        return in;
    }

    // Смотрим, что идет дальше: разделитель ':' или сразу следующее число
    in >> ws; // пропускаем пробелы
    char nextChar = in.peek();
    if (nextChar == ':') {
        in >> sep1 >> m;
        in >> ws;
        if (in.peek() == ':') {
            in >> sep2 >> s;
        } else {
            in >> s;
        }
    } else {
        in >> m >> s;
    }

    t.hours = h;
    t.minutes = m;
    t.seconds = s;
    t.normalize();
    return in;
}

int main() {
    Time t1(1, 59, 65); // нормализуется в 02:00:05[cite: 4]
    Time t2(0, 2, 10);  // 00:02:10

    cout << "t1 = " << t1 << '\n';
    cout << "t2 = " << t2 << '\n';

    // Сложение
    Time t3 = t1 + t2;
    cout << "t1 + t2 = " << t3 << '\n';

    // Вычитание (нормальное)
    Time t4 = t1 - t2;
    cout << "t1 - t2 = " << t4 << '\n';

    // Вычитание (когда левый операнд меньше -> обнуление)
    Time t5 = t2 - t1;
    cout << "t2 - t1 = " << t5 << '\n';

    // Ввод с клавиатуры
    Time userTime;
    cout << "\nВведите время (например, 12:34:56 или 12 34 56): ";
    cin >> userTime;
    cout << "Вы ввели (нормализовано): " << userTime << '\n';

    return 0;
}