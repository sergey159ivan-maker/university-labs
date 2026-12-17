#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

class Part {
protected:
    string name;
    float weight;

    Part(string n, float w) : name(n), weight(w) {}

public:
    virtual ~Part() {}

    virtual void show() const {
        cout << "Деталь: " << name << ", вес: " << weight << " кг" << endl;
    }

    string getName() const { return name; }
    float getWeight() const { return weight; }

    template <typename T>
    friend void addToStorage(vector<Part*>& storage, string n, float w);
};

class Assembly : public Part {
private:
    int partCount;

protected:
    Assembly(string n, float w, int pc) : Part(n, w), partCount(pc) {}

public:
    void show() const override {
        cout << "Сборка: " << name << ", вес: " << weight << " кг, деталей: " << partCount << endl;
    }

    int getPartCount() const { return partCount; }

    template <typename T>
    friend void addToStorage(vector<Part*>& storage, string n, float w, int pc);
};

template <typename T>
void addToStorage(vector<Part*>& storage, string n, float w) {
    storage.push_back(new Part(n, w));
}

template <typename T>
void addToStorage(vector<Part*>& storage, string n, float w, int pc) {
    storage.push_back(new Assembly(n, w, pc));
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    vector<Part*> storage;

    addToStorage<void>(storage, "Болт", 0.05f);
    addToStorage<void>(storage, "Гайка", 0.03f);
    addToStorage<void>(storage, "Двигатель", 15.5f, 24);
    addToStorage<void>(storage, "Шайба", 0.01f);
    addToStorage<void>(storage, "Редуктор", 8.2f, 12);

    cout << "=== Хранилище ===" << endl;
    for (const auto& p : storage) {
        p->show();
    }

    for (auto& p : storage) {
        delete p;
    }
    storage.clear();

    return 0;
}