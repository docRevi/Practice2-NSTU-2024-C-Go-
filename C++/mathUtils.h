#ifndef MATHUTILS_H
#define MATHUTILS_H

#include <vector>
#include <cstdint>
#include <iostream>

using namespace std;

using int128 = __int128;

int128 gcd(int128 a, int128 b);
int128 mod_inv(int128 a, int128 p);
bool millerTest(int128 n, int t = 8);
int128 mod_pow(int128 a, int128 exp, int128 p);

#endif