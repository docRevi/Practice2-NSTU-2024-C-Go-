#include <iostream>
#include <string>


#include "menuUtils.h"
#include "mathFuncs.h"
#include "PrintUtils.h"

using namespace std;

void showMenu(MenuMode mode) {
    // Вывод меню
    switch (mode) {
        case MenuMode::StartMenu:
            cout << "Выберите одну из следующих программ:" << endl;
        cout << "0. Выход из программы" << endl;
        cout << "1. Находит значение выражения a^x mod p" << endl;
        cout << "2. Находит значение d и (u, v) для выражения (c*d) mod m " << endl;
        cout << "3. Находит значение c выражения c^(-1) mod m = d" << endl;
        cout << "4. Шифрует строку при помощи алгоритма Шамира" << endl;
        cout << "5. Решает уравнение 275a + 145b = 10, а также находит цепную дробь выражения 275 / 145" << endl;
        cout << "6. Демонстрирует эмуляции атаки на алгоритм Шамира" << endl;
        cout << "Выберите одну из задач: ";
        break;
        case MenuMode::ExpModuleMenu:
            cout << "Введите a, x, p (где p - простое): ";
        break;
        case MenuMode::ModInverse1Menu:
            cout << "Введите c и m для выражения c*d mod m = 1: ";
        break;
        case MenuMode::ModInverse2Menu:
            cout << "Введите c и m для выражения c^(-1) mod m = d: ";
        break;
        case MenuMode::ShamirEncryptionMenu:
            cout << "Введите путь до шифруемого файла: ";
        break;
        case MenuMode::DiophantineMenu:
            break;
        case MenuMode::AttackSimulationsMenu:
            cout << "Симуляция атаки MitM на алгоритм Шамира: " << endl;
            cout << "Введите путь до файла для атаки" << endl;
        break;
        default:
            cout << ">>> Error: something wrong (showUserMenu function)";
        break;
    }
}

Program getUserChoice(MenuMode choice) {
    // Получение выбора пользователя
    string inputError = "Ошибка. Введите число от 0 до 6";

    while (true) {
        showMenu(choice);
        int userChoice = 0;
        try {
            cin >> userChoice;
            if (userChoice < 0 or userChoice > 6) {
                throw invalid_argument("invalid input");
            }
            cin.ignore();

            auto choice = static_cast<Program>(userChoice);
            return choice;
        }
        catch (const ios::failure& e) {
            userInputError(inputError);
        }
        catch (const exception& e) {
            userInputError(inputError);
        }
    }
}

void produceProgram(Program program, MenuMode mode) {
    // Запуск выполнения программы
    showMenu(mode);
    switch (program) {
        case Program::ExpModuleProgram:
            expModule();
        break;
        case Program::ModInverse1Program:
            modInverse1();
        break;
        case Program::ModInverse2Program:
            modInverse2();
        break;
        case Program::ShamirEncryptionProgram:
            shamir();
        break;
        case Program::DiophantineProgram:
            solveDiophant();
        break;
        case Program::AttackSimulationsProgram:
            mitm_attack_file();
        break;
        default:
            cout << ">>> Something wrong (executeTask function)" << endl;
        break;
    }
}

void userInputError(const string errorText) {
    // Вывод ошибки ввода
    cout << errorText << endl;

    cin.clear();
    cin.ignore();

    cout << "Попробуйте еще раз: ";
}

void clearConsole() {
    // Очистка консоли
    system("clear");
}
