#include <iostream>
#include <string>
#include <stdexcept>
#include <windows.h>

using namespace std;

class ProgramError {
protected:
    string message;
public:
    ProgramError(string msg) : message(msg) {}
    virtual ~ProgramError() {}
    virtual void show() const {
        cout << "Ошибка программы: " << message << endl;
    }
    virtual string getType() const { return "ProgramError"; }
};

class InsufficientPrivileges : public ProgramError {
public:
    InsufficientPrivileges() : ProgramError("Недостаточно привилегий") {}
    void show() const override {
        cout << "[" << getType() << "] " << message << endl;
    }
    string getType() const override { return "InsufficientPrivileges"; }
};

class ConversionError : public ProgramError {
public:
    ConversionError() : ProgramError("Ошибка преобразования") {}
    void show() const override {
        cout << "[" << getType() << "] " << message << endl;
    }
    string getType() const override { return "ConversionError"; }
};

class CannotConvertValue : public ProgramError {
public:
    CannotConvertValue() : ProgramError("Невозможно преобразовать значение") {}
    void show() const override {
        cout << "[" << getType() << "] " << message << endl;
    }
    string getType() const override { return "CannotConvertValue"; }
};

class CannotCastToInterface : public ProgramError {
public:
    CannotCastToInterface() : ProgramError("Невозможно привести к интерфейсу") {}
    void show() const override {
        cout << "[" << getType() << "] " << message << endl;
    }
    string getType() const override { return "CannotCastToInterface"; }
};

template <typename T>
class PtrArray {
private:
    T** data;
    int size;

public:
    PtrArray(int n) : size(n) {
        data = new T*[size];
        for (int i = 0; i < size; i++) {
            data[i] = nullptr;
        }
    }

    ~PtrArray() {
        for (int i = 0; i < size; i++) {
            delete data[i];
        }
        delete[] data;
    }

    T*& operator[](int index) {
        if (index < 0 || index >= size) {
            throw range_error("Индекс " + to_string(index) + " выходит за пределы массива (размер: " + to_string(size) + ")");
        }
        return data[index];
    }

    const T* operator[](int index) const {
        if (index < 0 || index >= size) {
            throw range_error("Индекс " + to_string(index) + " выходит за пределы массива (размер: " + to_string(size) + ")");
        }
        return data[index];
    }

    int getSize() const { return size; }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    cout << "=== Демонстрация шаблонного класса PtrArray ===" << endl;

    PtrArray<ProgramError> errors(4);

    errors[0] = new InsufficientPrivileges();
    errors[1] = new ConversionError();
    errors[2] = new CannotConvertValue();
    errors[3] = new CannotCastToInterface();

    cout << "\n--- Вывод всех объектов ---" << endl;
    for (int i = 0; i < errors.getSize(); i++) {
        errors[i]->show();
    }

    cout << "\n--- Демонстрация обработки range_error ---" << endl;
    try {
        cout << "Попытка обратиться к элементу с индексом 5..." << endl;
        errors[5]->show();
    } catch (const range_error& e) {
        cout << "Перехвачено исключение range_error: " << e.what() << endl;
    }

    try {
        cout << "Попытка обратиться к элементу с индексом -1..." << endl;
        errors[-1]->show();
    } catch (const range_error& e) {
        cout << "Перехвачено исключение range_error: " << e.what() << endl;
    }

    cout << "\n--- Демонстрация с другим типом (int) ---" << endl;
    PtrArray<int> numbers(3);
    numbers[0] = new int(10);
    numbers[1] = new int(20);
    numbers[2] = new int(30);

    for (int i = 0; i < numbers.getSize(); i++) {
        cout << "numbers[" << i << "] = " << *numbers[i] << endl;
    }

    cout << "\nПрограмма завершена. Память освобождена автоматически деструктором." << endl;

    return 0;
}