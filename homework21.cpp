#include <iostream>
#include <numeric> // для std::gcd (начиная с C++17)

using namespace std;

class Fraction {
private:
    int numerator;   // числитель
    int denominator; // знаменатель

    // Вспомогательный метод: приводим дробь к нормальному виду
    void normalize() {
        // Защита от нулевого знаменателя
        if (denominator == 0) {
            cout << "[Ошибка: знаменатель не может быть равен 0! Установлено 1]\n";
            denominator = 1;
        }

        // Если знаменатель отрицательный, переносим минус в числитель
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }

        // Если числитель 0, знаменатель делаем 1
        if (numerator == 0) {
            denominator = 1;
            return;
        }

        // Сокращаем дробь на наибольший общий делитель (НОД)
        int divisor = gcd(abs(numerator), abs(denominator));
        numerator /= divisor;
        denominator /= divisor;
    }

public:
    // Конструктор (по умолчанию 0/1)
    Fraction(int num = 0, int den = 1)
        : numerator(num), denominator(den) {
        normalize();
    }

    // --- ОПЕРАТОРЫ *= и /= (меняют текущий объект и возвращают ссылку на него) ---

    // Fraction *= Fraction
    Fraction& operator*=(const Fraction& other) {
        numerator *= other.numerator;
        denominator *= other.denominator;
        normalize();
        return *this;
    }

    // Fraction *= int
    Fraction& operator*=(int value) {
        numerator *= value;
        normalize();
        return *this;
    }

    // Fraction /= Fraction
    Fraction& operator/=(const Fraction& other) {
        if (other.numerator == 0) {
            cout << "[Ошибка: деление на ноль! Операция /= отменена]\n";
            return *this;
        }
        numerator *= other.denominator;
        denominator *= other.numerator;
        normalize();
        return *this;
    }

    // Fraction /= int
    Fraction& operator/=(int value) {
        if (value == 0) {
            cout << "[Ошибка: деление на ноль! Операция /= отменена]\n";
            return *this;
        }
        denominator *= value;
        normalize();
        return *this;
    }

    // --- ОПЕРАТОРЫ * и / (создают и возвращают новую дробь) ---

    // Fraction * Fraction
    Fraction operator*(const Fraction& other) const {
        Fraction result = *this;
        result *= other;
        return result;
    }

    // Fraction * int
    Fraction operator*(int value) const {
        Fraction result = *this;
        result *= value;
        return result;
    }

    // Fraction / Fraction
    Fraction operator/(const Fraction& other) const {
        Fraction result = *this;
        result /= other;
        return result;
    }

    // Fraction / int
    Fraction operator/(int value) const {
        Fraction result = *this;
        result /= value;
        return result;
    }

    // Метод для удобного вывода дроби
    void print() const {
        if (denominator == 1) {
            cout << numerator;
        } else {
            cout << numerator << "/" << denominator;
        }
    }

    // Дружественные операторы для случаев, когда int стоит СЛЕВА: int * Fraction и int / Fraction
    friend Fraction operator*(int value, const Fraction& f);
    friend Fraction operator/(int value, const Fraction& f);
};

// int * Fraction: целое число можно представить как дробь value / 1
Fraction operator*(int value, const Fraction& f) {
    return Fraction(value, 1) * f;
}

// int / Fraction: деление на дробь = умножение на перевернутую дробь
Fraction operator/(int value, const Fraction& f) {
    if (f.numerator == 0) {
        cout << "[Ошибка: деление на ноль!]\n";
        return Fraction(0, 1);
    }
    return Fraction(value * f.denominator, f.numerator);
}

int main() {
    Fraction a(1, 2); // 1/2
    Fraction b(3, 4); // 3/4

    cout << "a = "; a.print();
    cout << ", b = "; b.print();
    cout << "\n\n";

    // Задание 1: умножение
    Fraction m1 = a * b; // Fraction * Fraction -> 3/8
    Fraction m2 = 3 * a; // int * Fraction -> 3/2
    Fraction m3 = a * 3; // Fraction * int -> 3/2

    cout << "a * b = "; m1.print(); cout << '\n';
    cout << "3 * a = "; m2.print(); cout << '\n';
    cout << "a * 3 = "; m3.print(); cout << '\n';

    Fraction m4(2, 5);
    m4 *= Fraction(5, 2); // 2/5 * 5/2 = 1
    cout << "m4 *= 5/2 -> "; m4.print(); cout << "\n\n";

    // Задание 2: деление
    Fraction d1 = a / b; // Fraction / Fraction -> (1/2) / (3/4) = 2/3
    Fraction d2 = 2 / b; // int / Fraction -> 2 / (3/4) = 8/3
    Fraction d3 = a / 2; // Fraction / int -> (1/2) / 2 = 1/4

    cout << "a / b = "; d1.print(); cout << '\n';
    cout << "2 / b = "; d2.print(); cout << '\n';
    cout << "a / 2 = "; d3.print(); cout << '\n';

    Fraction d4(3, 4);
    d4 /= 3; // (3/4) / 3 = 1/4
    cout << "d4 /= 3 -> "; d4.print(); cout << '\n';

    return 0;
}