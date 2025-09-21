#include <iostream>
#include <fstream>

#include "PrintUtils.h"
#include "mathUtils.h"
#include "menuUtils.h"
#include "mathFuncs.h"

using namespace std;

ostream& operator<<(ostream& os, int128 value) {
    if (value == 0) {
        os << "0";
        return os;
    }
    
    bool is_negative = false;
    if (value < 0) {
        is_negative = true;
        value = -value;
    }
    
    string result;
    int128 temp = value;
    
    while (temp > 0) {
        char digit = '0' + (temp % 10);
        result = digit + result;
        temp /= 10;
    }
    
    if (is_negative) {
        result = "-" + result;
    }
    
    os << result;
    return os;
}

istream& operator>>(istream& is, int128& value) {
    string input;
    is >> input;
    
    value = 0;
    bool is_negative = false;
    size_t start_index = 0;
    
    if (!input.empty() && input[0] == '-') {
        is_negative = true;
        start_index = 1;
    }
    
    for (size_t i = start_index; i < input.size(); i++) {
        char c = input[i];
        if (!isdigit(c)) {
            is.setstate(ios::failbit);
            return is;
        }
        value = value * 10 + (c - '0');
    }
    
    if (is_negative) {
        value = -value;
    }
    
    return is;
}

void expModule() {
    cin.exceptions(ios::failbit);

    int128 a = 0, x = 0, p = 0;
    string inputError = "Ошибка ввода. Введите 3 целых числа";
    string invalidP = "Ошибка. Число p должно быть простым";

    while (true) {
        try {
            cin >> a >> x >> p;
            if (!millerTest(p)) {
                throw invalid_argument("invalid p");
            }
            break;
        }
        catch (const ios_base::failure& e) {
            userInputError(inputError);
        }
        catch (const exception& e) {
            userInputError(invalidP);
        }
    }

    int128 result = mod_pow(a, x, p);
    cout << a << "^" << x << " mod " << p << "=" << result << endl;
}

void modInverse1() {
    int128 c = 0, m = 0;
    cin.exceptions(ios::failbit);

    string inputError = "Введите 2 целых числа.";
    string invalidArgument = "m должно быть больше 0. c и m должны быть взаимно простыми.";
    
    while (true) {
        try {
            cin >> c >> m;
            if (m < 1) {
                throw invalid_argument("invalid_m");
            } else if (gcd(c, m) != 1) {
                throw invalid_argument("invalid_gcd(c,m)");
            }
            break;
        } catch (const ios_base::failure& e) {
            userInputError(inputError);
        } catch (const exception& e) {
            userInputError(invalidArgument);
        }
    }

    auto [nod, u, v] = extendedEuclid(c, m);
    int128 d = (u % m + m) % m;

    cout << c << "*d mod " << m << " = 1" << endl;
    cout << "d = " << d << endl << endl;
}

void modInverse2() {
    int128 c = 0, m = 0;
    string inputError = "Введите 2 целых числа";
    string invalidArgument = "m должно быть больше 0. Числа c и m должны быть взаимно простыми.";
    
    while (true) {
        try {
            cin >> c >> m;
            if (m < 1) {
                throw invalid_argument("invalid_argument");
            } else if (gcd(c, m) != 1) {
                throw invalid_argument("invalid_gcd(c, m)");
            }
            break;
        } catch (const ios::failure& e) {
            userInputError(inputError);
        } catch (const exception& e) {
            userInputError(invalidArgument);
        }
    }

    auto [nod, u, v] = extendedEuclid(c, m);
    int128 d = (u % m + m) % m;

    cout << c << "^(-1) mod " << m << " = " << d << endl << endl;
}

void solveDiophant() {
    int128 a = 275, b = 145, d = 10;
    int128 x = 0, y = 0;
    vector<int128> chainFractions;

    string inputError = "Невозможно решить при заданных значениях.";
    try {
        solveDiophantine(a, b, d, x, y, chainFractions);
        cout << "Найденный X: " << x << endl;
        cout << "Найденный Y: " << y << endl;

        cout << "Цепная дробь: [";
        for (size_t i = 0; i < chainFractions.size(); i++) {
            cout << chainFractions[i];
            if (i == 0) cout << "; ";
            else if (i != chainFractions.size() - 1) cout << ", ";
        }
        cout << "]" << endl;

        cout << "Решение уравнения: " << a << "*x + " << b << "*y = " << d << ":\n";
        cout << "x = " << x << "\ny = " << y << endl << endl;
    } catch(const exception& e) {
        userInputError(inputError);
    }
}

void readShamirParameters(int128& p, int128& a, int128& b) {
    string inputError = "Введите 3 целых числа.";
    string invalidArguments = "p, a и b не могут быть меньше 1. Также a и b не могут быть больше p.";
    while (true) {
        try {
            cout << "Введите p, a и b: ";
            cin >> p >> a >> b;

            if (p < 1 || a < 1 || b < 1 || a > p || b > p)
                throw invalid_argument("invalid_args");

            break;
        } catch (const ios::failure& e) {
            userInputError(inputError);
        } catch (const exception& e) {
            userInputError(invalidArguments);
        }
    }
    cin.ignore();
}

void shamir(){
    string filePathError = "Ошибка ввода. Такого файла не существует.";

    string input_file;
    
    while (true) {
        try {
            getline(cin, input_file);
            ifstream file(input_file, ios::binary);
            if (!file)
                throw invalid_argument("invalid_file_path");
            break;
        } catch (const exception& e) {
            cout << "Ошибка (" << e.what() << "): " << filePathError << endl;
            cout << "Попробуйте еще раз: ";
        }
    }

    shamir_crypt(input_file);
}

void mitm_attack_file() {
    string filePathError = "Ошибка ввода. Такого файла не существует.";
    string input_file;
    
    while (true) {
        try {
            getline(cin, input_file);
            ifstream file(input_file, ios::binary);
            if (!file)
                throw invalid_argument("invalid_file_path");
            break;
        } catch (const exception& e) {
            cout << "Ошибка (" << e.what() << "): " << filePathError << endl;
            cout << "Попробуйте еще раз: ";
        }
    }

    const string& output_file = "MitMDemo.txt";
    int128 c = 0;

    int128 a = 0, b = 0, p = 0;

    readShamirParameters(p, a, b);

    if (gcd(a, p) != 1 || gcd(b, p) != 1) {
        throw runtime_error("Числа a и b должны быть взаимно простыми с p");
    }

    cout << "Введите взаимнопростое с p-1 целое число с для симуляции атаки" << endl;

    while (true){
        try{
            cin >> c;
            if (c < 0 || gcd(c, p-1) != 1){
                throw invalid_argument("Число с должно быть простым и взаимнопростым с p-1");
            }
            break;
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << endl;
            cout << "Попробуйте еще раз." << endl;
            
            cin.clear();
            cin.ignore();
    }
    }
    int128 c_inv = mod_inv(c, p-1);
    
    ifstream test_in(input_file, ios::binary);
    if (!test_in) throw runtime_error("Не удалось открыть файл");
    
    char first_byte;
    test_in.get(first_byte);
    test_in.close();
    
    int128 first_message = static_cast<int128>(static_cast<unsigned char>(first_byte));
    int128 m3_intercepted = mitm_attack_byte(first_message, p, a, b, c, c_inv);
    
    int128 found_b = 0;
    for (int128 b_candidate = 1; b_candidate < p; b_candidate++) {
        if (mod_pow(first_message, b_candidate, p) == m3_intercepted) {
            found_b = b_candidate;
            break;
        }
    }
    
    if (found_b == 0) {
        throw runtime_error("Ева не смогла найти ключ b");
    }
    
    int128 found_b_inv = mod_inv(found_b, p-1);
    
    cout << "Ева нашла ключ Боба: b = " << (long long)found_b << endl;
    cout << "Ева вычислила b_inv = " << (long long)found_b_inv << endl;
    

    ifstream in(input_file, ios::binary);
    ofstream out(output_file, ios::binary);
    
    if (!in || !out) {
        throw runtime_error("Не удалось открыть файлы");
    }
    
    cout << "Начало MitM атаки на файл..." << endl;
    
    char byte;
    int byte_count = 0;

    while (in.get(byte)) {
        int128 original_byte = static_cast<int128>(static_cast<unsigned char>(byte));
        
        int128 m3 = mitm_attack_byte(original_byte, p, a, b, c, c_inv);
        
        int128 decrypted = mod_pow(m3, found_b_inv, p);
        
        char result_byte = static_cast<char>(static_cast<unsigned char>(decrypted));
        out.put(result_byte);
        
        byte_count++;
        if (byte_count % 100 == 0) {
            cout << "Обработано " << byte_count << " байт" << endl;
        }
    }
    
    in.close();
    out.close();
    
    cout << "MitM атака завершена! Обработано " << byte_count << " байт" << endl;
    cout << "Расшифрованный файл: " << output_file << endl;
}