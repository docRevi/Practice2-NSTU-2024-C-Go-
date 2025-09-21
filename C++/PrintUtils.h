#ifndef PRINTUTILS_H
#define PRINTUTILS_H

#include <cstdint>

using namespace std;

using int128 = __int128;

ostream& operator<<(ostream& os, int128 value);
istream& operator>>(istream& is, int128& value);

void expModule();
void modInverse1();
void modInverse2();
void solveDiophant();
void shamir();
void readShamirParameters(int128& p, int128& a, int128& b);
void mitm_attack_file();

#endif //PRINTUTILS_H
