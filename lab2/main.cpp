#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

class Publication {
protected:
    string title;
    float price;

public:
    Publication() : title(""), price(0.0f) {}

    void getdata() {
        cout << "Введите название: ";
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
        cin.ignore();
    }

    void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << " руб." << endl;
    }
};

class Book : public Publication {
private:
    int pages;

public:
    Book() : Publication(), pages(0) {}

    void getdata() {
        cout << "\n--- Книга ---" << endl;
        Publication::getdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
        cin.ignore();
    }

    void putdata() const {
        cout << "\n=== Книга ===" << endl;
        Publication::putdata();
        cout << "Количество страниц: " << pages << endl;
    }
};

class Tape : public Publication {
private:
    float duration;

public:
    Tape() : Publication(), duration(0.0f) {}

    void getdata() {
        cout << "\n--- Аудиозапись ---" << endl;
        Publication::getdata();
        cout << "Введите время записи (в минутах): ";
        cin >> duration;
        cin.ignore();
    }

    void putdata() const {
        cout << "\n=== Аудиозапись ===" << endl;
        Publication::putdata();
        cout << "Время записи: " << duration << " мин." << endl;
    }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Book book;
    Tape tape;

    cout << "===== Ввод данных =====" << endl;
    book.getdata();
    tape.getdata();

    cout << "\n===== Вывод данных =====" << endl;
    book.putdata();
    tape.putdata();

    return 0;
}