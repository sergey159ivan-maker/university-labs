#include <iostream>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int n;
    std::cout << "Введите размер массива n: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Ошибка: размер массива должен быть больше нуля.\n";
        return 1;
    }

    int* arr = new int[n];

    std::cout << "Введите " << n << " целых чисел:\n";
    for (int i = 0; i < n; ++i) {
        std::cin >> arr[i];
    }

    std::cout << "\n--- Содержимое массива ---\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "arr[" << i << "] = " << arr[i] << "\n";
    }

    std::cout << "\n--- Анализ памяти ---\n";
    std::cout << "Адрес начала массива (arr): " << static_cast<void*>(arr) << "\n";
    std::cout << "Размер одного элемента (sizeof(int)): " << sizeof(int) << " байт\n\n";

    std::cout << std::left << std::setw(8) << "Индекс"
              << std::setw(10) << "Значение"
              << std::setw(20) << "Адрес элемента"
              << "Смещение (байт)\n";
    std::cout << std::string(55, '-') << "\n";

    for (int i = 0; i < n; ++i) {
        int* current_addr = &arr[i];


        ptrdiff_t distance_bytes = reinterpret_cast<char*>(current_addr) - reinterpret_cast<char*>(arr);

        std::cout << std::left << std::setw(8) << i
                  << std::setw(10) << arr[i]
                  << std::setw(20) << static_cast<void*>(current_addr)
                  << distance_bytes << "\n";
    }


    delete[] arr;

    std::cout << "\nПамять успешно освобождена. Утечек памяти нет.\n";

    return 0;
}