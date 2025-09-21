#include "mathUtils.h"
#include <random>
#include <ctime>
#include <set>
#include <iostream>

using namespace std;

int128 gcd(int128 a, int128 b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int128 mod_inv(int128 a, int128 p) {
    int128 t = 0, newt = 1;
    int128 r = p, newr = a;
    
    while (newr != 0) {
        int128 quotient = r / newr;
        tie(t, newt) = make_pair(newt, t - quotient * newt);
        tie(r, newr) = make_pair(newr, r - quotient * newr);
    }
    
    if (r > 1) throw runtime_error("Число не обратимо по модулю");
    if (t < 0) t += p;
    return t;
}

int128 mod_pow(int128 a, int128 exp, int128 p) {
    int128 result = 1;
    int128 base = a % p;
    
    while (exp > 0) {
        if (exp & 1) {
            result = (result * base) % p;
        }
        base = (base * base) % p;
        exp >>= 1;
    }
    return result;
}

bool millerTest(int128 n, int t) {
    if (n == 2 || n == 3 || n == 5 || n == 7) return true;
    if (n < 10) return false;

    mt19937_64 rng(time(nullptr));
    set<int128> nums;
    
    while (nums.size() < t) {
        nums.insert(rng() % (n - 2) + 2);
    }

    for (auto& a : nums) {
        int128 result = mod_pow(a, n - 1, n);
        if (result != 1) return false;
    }
    
    return true;
}
