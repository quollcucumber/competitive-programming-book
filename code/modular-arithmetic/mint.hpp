#pragma once
#include <bits/stdc++.h>
using namespace std;

// Integers modulo MOD. MOD must be prime for inverse() and /, and below 2^30.
template <int MOD>
struct ModInt {
    int v;  // always in [0, MOD)
    ModInt(long long x = 0) : v((int)(x % MOD)) { if (v < 0) v += MOD; }

    ModInt& operator+=(ModInt o) { if ((v += o.v) >= MOD) v -= MOD; return *this; }
    ModInt& operator-=(ModInt o) { if ((v -= o.v) < 0) v += MOD; return *this; }
    ModInt& operator*=(ModInt o) { v = (int)((long long)v * o.v % MOD); return *this; }
    ModInt& operator/=(ModInt o) { return *this *= o.inverse(); }

    friend ModInt operator+(ModInt a, ModInt b) { return a += b; }
    friend ModInt operator-(ModInt a, ModInt b) { return a -= b; }
    friend ModInt operator*(ModInt a, ModInt b) { return a *= b; }
    friend ModInt operator/(ModInt a, ModInt b) { return a /= b; }
    friend bool operator==(ModInt a, ModInt b) { return a.v == b.v; }
    friend ostream& operator<<(ostream& os, ModInt a) { return os << a.v; }

    ModInt pow(long long e) const {  // e >= 0
        ModInt result = 1, a = *this;
        for (; e > 0; e >>= 1, a *= a)
            if (e & 1) result *= a;
        return result;
    }
    ModInt inverse() const { return pow(MOD - 2); }  // v != 0, Fermat
};
using mint = ModInt<1000000007>;
