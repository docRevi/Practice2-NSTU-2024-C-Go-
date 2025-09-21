#include <iostream>
#include <fstream>
#include <random>
#include <ctime>
#include <string>
#include <algorithm>
#include <limits>

#include "mathFuncs.h"
#include "menuUtils.h"
#include "mathUtils.h"
#include "PrintUtils.h"

using namespace std;

tuple<int128, int128, int128> extendedEuclid(int128 a, int128 b) {
    if (b == 0) {
        return {a, 1, 0};
    }

    int128 nod = 0, u1 = 0, v1 = 0;
    tie(nod, u1, v1) = extendedEuclid(b, a % b);

    int128 u = v1;
    int128 v = u1 - (a / b) * v1;

    return {nod, u, v};
}

void shamir_crypt(const string& input_file) {
    int128 a = 0, b = 0, p = 0;

    readShamirParameters(p, a, b);

    if (gcd(a, p) != 1 || gcd(b, p) != 1) {
        throw runtime_error("Числа a и b должны быть взаимно простыми с p");
    }

    int128 a_inv = mod_inv(a,p-1);
    int128 b_inv = mod_inv(b,p-1);

    string M1file = "M1.txt";
    string M2file = "M2.txt";
    string M3file = "M3.txt";
    string output_file = "output.txt";

    ifstream in(input_file, ios::binary);
    if (!in) throw runtime_error("Не удалось открыть входной файл: " + input_file);

    ofstream out1(M1file, ios::binary);
    ofstream out2(M2file, ios::binary);
    ofstream out3(M3file, ios::binary);
    ofstream out_final(output_file, ios::binary);

    if (!out1 || !out2 || !out3 || !out_final) {
        throw runtime_error("Не удалось создать выходные файлы");
    }

    char byte;
    while (in.get(byte)) {
        int128 m = static_cast<int128>(static_cast<unsigned char>(byte));
        
        int128 m1 = mod_pow(m, a, p);
        char m1_char = static_cast<char>(static_cast<unsigned char>(m1));
        out1 << m1_char;
        
        int128 m2 = mod_pow(m1, b, p);
        char m2_char = static_cast<char>(static_cast<unsigned char>(m2));
        out2 << m2_char;
        
        int128 m3 = mod_pow(m2, a_inv, p);
        char m3_char = static_cast<char>(static_cast<unsigned char>(m3));
        out3 << m3_char;
        
        int128 result = mod_pow(m3, b_inv, p);
        char result_byte = static_cast<char>(static_cast<unsigned char>(result));
        out_final << result_byte;
    }

    in.close();
    out1.close();
    out2.close();
    out3.close();
    out_final.close();

    cout << "Шифрование завершено успешно!" << endl;
    cout << "Созданы файлы:" << endl;
    cout << "M1.txt - результаты первого шага" << endl;
    cout << "M2.txt - результаты второго шага" << endl;
    cout << "M3.txt - результаты третьего шага" << endl;
    cout << "output.txt - итоговый результат" << endl;
}

void solveDiophantine(int128 a, int128 b, int128 c, int128& x, int128& y, vector<int128>& chainFractions) {
    int128 nod = gcd(gcd(a, b), c);
    int128 finalCoef = c / nod;

    a /= nod;
    b /= nod;
    c /= nod;

    int128 numerator = a;
    int128 denominator = b;

    int termCount = 0;
    while (denominator != 1) {
        chainFractions.push_back(numerator / denominator);
        int128 remains = numerator % denominator;
        numerator = denominator;
        denominator = remains;
        termCount++;
    }

    int128 finalNumerator = 1;
    int128 finalDenominator = chainFractions[termCount - 1];
    
    for (int i = chainFractions.size() - 2; i >= 0; i--) {
        finalNumerator = chainFractions[i] * finalDenominator + finalNumerator;
        swap(finalNumerator, finalDenominator);
    }

    x = (termCount % 2 == 1 ? -1 : 1) * finalNumerator * finalCoef;
    y = (termCount % 2 == 0 ? -1 : 1) * finalDenominator * finalCoef;
}

int128 mitm_attack_byte(int128 byte, int128 p, int128 a, int128 b, int128 c, int128 c_inv) {
    int128 m1 = mod_pow(byte, a, p);

    int128 m1_modified = mod_pow(m1, c, p);
    
    int128 m2_prime = mod_pow(m1_modified, b, p);
  
    int128 m2_restored = mod_pow(m2_prime, c_inv, p);

    int128 a_inv = mod_inv(a, p-1);
    int128 m3 = mod_pow(m2_restored, a_inv, p);
    
    return m3;
}