#include <iostream>
#include <string>

using namespace std;

class Book {
private:
    string author;     // автор
    string title;      // название
    string publisher;  // издательство
    int year;          // год выпуска
    int pages;         // количество страниц

public:
    // explicit-конструктор с параметрами (используем список инициализации)
    explicit Book(const string& bookAuthor,
                  const string& bookTitle,
                  const string& bookPublisher,
                  int bookYear,
                  int bookPages)
        : author(bookAuthor),
          title(bookTitle),
          publisher(bookPublisher),
          year(bookYear),
          pages(bookPages) {}

    // Константные методы для получения данных (геттеры)
    string getAuthor() const {
        return author;
    }

    string getPublisher() const {
        return publisher;
    }

    int getYear() const {
        return year;
    }

    // Константный метод для вывода информации о книге
    void print() const {
        cout << "Автор: " << author
             << " | Название: \"" << title << "\""
             << " | Издательство: " << publisher
             << " | Год: " << year
             << " | Страниц: " << pages << '\n';
    }
};

int main() {
    // Создаем массив объектов Book
    const int size = 4;
    Book books[size] = {
        Book("Роберт Мартин", "Чистый код", "Питер", 2017, 464),
        Book("Бьёрн Страуструп", "Язык программирования C++", "Вильямс", 2011, 1136),
        Book("Роберт Мартин", "Идеальный программист", "Питер", 2012, 240),
        Book("Скотт Майерс", "Эффективный и современный C++", "Вильямс", 2016, 304)
    };

    // 1. Список книг заданного автора
    string targetAuthor = "Роберт Мартин";
    cout << "=== Книги автора: " << targetAuthor << " ===\n";
    for (int i = 0; i < size; ++i) {
        if (books[i].getAuthor() == targetAuthor) {
            books[i].print();
        }
    }

    // 2. Список книг, выпущенных заданным издательством
    string targetPublisher = "Вильямс";
    cout << "\n=== Книги издательства: " << targetPublisher << " ===\n";
    for (int i = 0; i < size; ++i) {
        if (books[i].getPublisher() == targetPublisher) {
            books[i].print();
        }
    }

    // 3. Список книг, выпущенных после заданного года
    int targetYear = 2015;
    cout << "\n=== Книги, выпущенные после " << targetYear << " года ===\n";
    for (int i = 0; i < size; ++i) {
        if (books[i].getYear() > targetYear) {
            books[i].print();
        }
    }

    return 0;
}












#include <iostream>
#include <string>

using namespace std;

class Worker {
private:
    string fullName;   // ФИО
    string position;   // должность
    int startYear;     // год поступления на работу
    double salary;     // зарплата

public:
    // explicit-конструктор
    explicit Worker(const string& workerFullName,
                    const string& workerPosition,
                    int workerStartYear,
                    double workerSalary)
        : fullName(workerFullName),
          position(workerPosition),
          startYear(workerStartYear),
          salary(workerSalary) {}

    // Константные методы
    string getPosition() const {
        return position;
    }

    double getSalary() const {
        return salary;
    }

    int getExperience(int currentYear) const {
        return currentYear - startYear;
    }

    void print() const {
        cout << "ФИО: " << fullName
             << " | Должность: " << position
             << " | Год приема: " << startYear
             << " | Зарплата: " << salary << '\n';
    }
};

int main() {
    const int currentYear = 2026;
    const int size = 4;

    // Создаем массив объектов Worker
    Worker workers[size] = {
        Worker("Иванов Иван Иванович", "Программист", 2018, 2500.0),
        Worker("Петрова Анна Сергеевна", "Тестировщик", 2023, 1600.0),
        Worker("Сидоров Олег Петрович", "Программист", 2015, 3200.0),
        Worker("Коваленко Мария Дмитриевна", "Менеджер", 2020, 2100.0)
    };

    // 1. Работники, стаж которых превышает заданное число лет
    int minExperience = 7;
    cout << "=== Работники со стажем более " << minExperience << " лет ===\n";
    for (int i = 0; i < size; ++i) {
        if (workers[i].getExperience(currentYear) > minExperience) {
            workers[i].print();
        }
    }

    // 2. Работники, зарплата которых превышает заданную
    double minSalary = 2000.0;
    cout << "\n=== Работники с зарплатой выше " << minSalary << " ===\n";
    for (int i = 0; i < size; ++i) {
        if (workers[i].getSalary() > minSalary) {
            workers[i].print();
        }
    }

    // 3. Работники, занимающие заданную должность
    string targetPosition = "Программист";
    cout << "\n=== Работники на должности: " << targetPosition << " ===\n";
    for (int i = 0; i < size; ++i) {
        if (workers[i].getPosition() == targetPosition) {
            workers[i].print();
        }
    }

    return 0;
}