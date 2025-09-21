#ifndef MATHFUNCS_H
#define MATHFUNCS_H

#include <vector>
#include <cstdint>

using namespace std;

using int128 = __int128;

tuple<int128, int128, int128> extendedEuclid(int128 a, int128 b);
void shamir_crypt(const string& input_file);
int128 mitm_attack_byte(int128 byte, int128 p, int128 a, int128 b, int128 c, int128 c_inv);
void solveDiophantine(int128 a, int128 b, int128 c, int128& x, int128& y, vector<int128>& chainFractions);

#endif