#include <iostream>
#include "../Polynom/polynom.h"
#include "../Monom/monom.h"
#include <vector>
#include <windows.h>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    std::vector<Polynom> polynomials;

    std::cout << "========== ВВОД ПОЛИНОМОВ ==========\n";

    int count;
    std::cout << "Сколько полиномов хотите ввести? ";
    std::cin >> count;

    for (int i = 0; i < count; i++) {
        std::cout << "\n--- Ввод полинома " << i + 1 << " ---\n";
        Polynom p;
        p.input();
        polynomials.push_back(p);
        std::cout << "Полином " << i + 1 << " добавлен!\n";
    }

    std::cout << "\n========== ВСЕ ПОЛИНОМЫ ==========\n";
    for (size_t i = 0; i < polynomials.size(); i++) {
        std::cout << "Полином " << i + 1 << ": ";
        polynomials[i].print();
    }
    std::cout << "===================================\n";

    int choice;
    do {
        std::cout << "\n========== МЕНЮ ==========\n";
        std::cout << "1. Создать новый полином\n";
        std::cout << "2. Показать все полиномы\n";
        std::cout << "3. Сложить два полинома\n";
        std::cout << "4. Вычесть два полинома\n";
        std::cout << "5. Умножить два полинома\n";
        std::cout << "6. Разделить два полинома\n";
        std::cout << "7. Умножить полином на число\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите: ";
        std::cin >> choice;

        switch (choice) {
        case 1: {
            Polynom p;
            std::cout << "\n--- Новый полином ---\n";
            p.input();
            polynomials.push_back(p);
            std::cout << "Полином добавлен под номером " << polynomials.size() << "!\n";
            break;
        }

        case 2: {
            if (polynomials.empty()) {
                std::cout << "Список пуст!\n";
            }
            else {
                std::cout << "\n--- Список полиномов ---\n";
                for (size_t i = 0; i < polynomials.size(); i++) {
                    std::cout << i + 1 << ". ";
                    polynomials[i].print();
                }
            }
            break;
        }

        case 3: {
            if (polynomials.size() < 2) {
                std::cout << "Нужно минимум 2 полинома!\n";
                break;
            }
            int a, b;
            std::cout << "Введите номера двух полиномов: ";
            std::cin >> a >> b;
            if (a < 1 || a >(int)polynomials.size() || b < 1 || b >(int)polynomials.size()) {
                std::cout << "Неверный номер!\n";
                break;
            }

            std::cout << "\n";
            std::cout << "Первое слагаемое: ";
            polynomials[a - 1].print();
            std::cout << "Второе слагаемое: ";
            polynomials[b - 1].print();

            Polynom res = polynomials[a - 1] + polynomials[b - 1];
            std::cout << "Результат: ";
            res.print();

            char save;
            std::cout << "Сохранить результат как новый полином? (y/n): ";
            std::cin >> save;
            if (save == 'y' || save == 'Y') {
                polynomials.push_back(res);
                std::cout << "Сохранено под номером " << polynomials.size() << "!\n";
            }
            break;
        }

        case 4: {
            if (polynomials.size() < 2) {
                std::cout << "Нужно минимум 2 полинома!\n";
                break;
            }
            int a, b;
            std::cout << "Введите номера двух полиномов: ";
            std::cin >> a >> b;
            if (a < 1 || a >(int)polynomials.size() || b < 1 || b >(int)polynomials.size()) {
                std::cout << "Неверный номер!\n";
                break;
            }

            std::cout << "\n";
            std::cout << "Уменьшаемое: ";
            polynomials[a - 1].print();
            std::cout << "Вычитаемое: ";
            polynomials[b - 1].print();

            Polynom res = polynomials[a - 1] - polynomials[b - 1];
            std::cout << "Результат: ";
            res.print();

            char save;
            std::cout << "Сохранить результат как новый полином? (y/n): ";
            std::cin >> save;
            if (save == 'y' || save == 'Y') {
                polynomials.push_back(res);
                std::cout << "Сохранено под номером " << polynomials.size() << "!\n";
            }
            break;
        }

        case 5: {
            if (polynomials.size() < 2) {
                std::cout << "Нужно минимум 2 полинома!\n";
                break;
            }
            int a, b;
            std::cout << "Введите номера двух полиномов: ";
            std::cin >> a >> b;
            if (a < 1 || a >(int)polynomials.size() || b < 1 || b >(int)polynomials.size()) {
                std::cout << "Неверный номер!\n";
                break;
            }

            std::cout << "\n";
            std::cout << "Множимое: ";
            polynomials[a - 1].print();
            std::cout << "Множитель: ";
            polynomials[b - 1].print();

            Polynom res = polynomials[a - 1] * polynomials[b - 1];
            std::cout << "Результат: ";
            res.print();

            char save;
            std::cout << "Сохранить результат как новый полином? (y/n): ";
            std::cin >> save;
            if (save == 'y' || save == 'Y') {
                polynomials.push_back(res);
                std::cout << "Сохранено под номером " << polynomials.size() << "!\n";
            }
            break;
        }

        case 6: {
            if (polynomials.size() < 2) {
                std::cout << "Нужно минимум 2 полинома!\n";
                break;
            }
            int a, b;
            std::cout << "Введите номер делимого и делителя: ";
            std::cin >> a >> b;
            if (a < 1 || a >(int)polynomials.size() || b < 1 || b >(int)polynomials.size()) {
                std::cout << "Неверный номер!\n";
                break;
            }

            std::cout << "\n";
            std::cout << "Делимое: ";
            polynomials[a - 1].print();
            std::cout << "Делитель: ";
            polynomials[b - 1].print();
            std::cout << "\n";

            try {
                Polynom res = polynomials[a - 1] / polynomials[b - 1];

                char save;
                std::cout << "Сохранить результат (только частное) как новый полином? (y/n): ";
                std::cin >> save;
                if (save == 'y' || save == 'Y') {
                    polynomials.push_back(res);
                    std::cout << "Сохранено под номером " << polynomials.size() << "!\n";
                }
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << std::endl;
            }
            break;
        }

        case 7: {
            if (polynomials.empty()) {
                std::cout << "Список пуст!\n";
                break;
            }
            int idx;
            double num;
            std::cout << "Введите номер полинома и число: ";
            std::cin >> idx >> num;
            if (idx < 1 || idx >(int)polynomials.size()) {
                std::cout << "Неверный номер!\n";
                break;
            }

            std::cout << "\n";
            std::cout << "Полином: ";
            polynomials[idx - 1].print();
            std::cout << "Множитель: " << num << "\n";

            Polynom res = polynomials[idx - 1] * num;
            std::cout << "Результат: ";
            res.print();

            char save;
            std::cout << "Сохранить результат как новый полином? (y/n): ";
            std::cin >> save;
            if (save == 'y' || save == 'Y') {
                polynomials.push_back(res);
                std::cout << "Сохранено под номером " << polynomials.size() << "!\n";
            }
            break;
        }

        case 0:
            std::cout << "Программа завершена.\n";
            break;

        default:
            std::cout << "Неверный выбор! Пожалуйста, выберите пункт от 0 до 7.\n";
        }

    } while (choice != 0);

    system("pause");
    return 0;
}