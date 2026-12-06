#include <iostream>
#include <cstring> // для strlen, strcpy, strncpy, strcat

#pragma once

using namespace std;

class MyString {
private:
    char* str; // динамическая строка (заканчивается нулевым символом '\0')

    // Вспомогательная функция: безопасно копирует C-строку в str
    void copyFrom(const char* source) {
        if (source == nullptr) {
            str = new char[1];
            str[0] = '\0';
            return;
        }
        size_t length = strlen(source);
        str = new char[length + 1];
        strcpy(str, source);
    }

public:
    // Конструктор по умолчанию (создает пустую строку "")
    MyString() {
        str = new char[1];
        str[0] = '\0';
    }

    // Конструктор из обычной строки (например, MyString s("Hello");)
    explicit MyString(const char* source) {
        copyFrom(source);
    }

    // Конструктор копирования (нужен при работе с динамической памятью)
    MyString(const MyString& other) {
        copyFrom(other.str);
    }

    // Оператор присваивания копированием (s1 = s2;)
    MyString& operator=(const MyString& other) {
        if (this != &other) {
            delete[] str;
            copyFrom(other.str);
        }
        return *this;
    }

    // Деструктор: освобождаем память
    ~MyString() {
        delete[] str;
    }

    // 1. erase() — заменяет текущую строку на пустую[cite: 2]
    void erase() {
        delete[] str;
        str = new char[1];
        str[0] = '\0';
    }

    // 2. replace(pos, len, new_str) — вырезает кусок длины len с позиции pos
    // и вставляет на его место new_str (меняет строку на месте)[cite: 2]
    void replace(size_t pos, size_t len, const char* new_str) {
        size_t oldLen = strlen(str);

        // Если pos вышел за пределы строки, ставим его в конец
        if (pos > oldLen) {
            pos = oldLen;
        }

        // Нельзя удалить больше символов, чем есть после pos
        if (len > oldLen - pos) {
            len = oldLen - pos;
        }

        const char* insertStr = (new_str != nullptr) ? new_str : "";
        size_t insertLen = strlen(insertStr);

        // Новая длина строки = старая - удаленные символы + вставленные символы
        size_t newLen = oldLen - len + insertLen;
        char* buffer = new char[newLen + 1];

        // Шаг 1: копируем начало строки до pos
        strncpy(buffer, str, pos);
        buffer[pos] = '\0';

        // Шаг 2: добавляем новую строку new_str
        strcat(buffer, insertStr);

        // Шаг 3: добавляем хвост старой строки после удаленного фрагмента (pos + len)
        strcat(buffer, str + pos + len);

        // Заменяем старую строку на новую
        delete[] str;
        str = buffer;
    }

    // 3. at(index) — возвращает символ по переданному индексу[cite: 2]
    char at(size_t index) const {
        size_t length = strlen(str);
        if (index >= length) {
            cout << "\n[Ошибка: индекс " << index << " вне границ строки!]\n";
            return '\0';
        }
        return str[index];
    }

    // Вспомогательный метод для вывода строки
    void print() const {
        cout << str << '\n';
    }
};

int main() {
    MyString text("Hello, world!");
    cout << "Исходная строка: ";
    text.print();

    // Проверка at()
    cout << "Символ с индексом 7: " << text.at(7) << '\n';

    // Проверка replace(): с индекса 7 удаляем 5 символов ("world") и ставим "C++"
    text.replace(7, 5, "C++");
    cout << "После replace(7, 5, \"C++\"): ";
    text.print();

    // Проверка erase(): делаем строку пустой
    text.erase();
    cout << "После erase(): [";
    text.print(); // выведет пустую строку
    cout << "]\n";

    return 0;
}
