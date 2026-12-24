#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "string-hashing/mod61.hpp"

const ull BASE = randomBase();      // one base for the whole program

struct StringHash {
    vector<ull> pre, power;         // pre[i] = hash of the first i characters
    StringHash(const string& s) : pre(s.size() + 1, 0), power(s.size() + 1, 1) {
        for (size_t i = 0; i < s.size(); i++) {
            ull value = (unsigned char)s[i] + 1;   // never 0
            pre[i + 1] = addMod(mulMod(pre[i], BASE), value);
            power[i + 1] = mulMod(power[i], BASE);
        }
    }
    // Hash of s[l], ..., s[r-1]. Needs 0 <= l <= r <= n.
    ull get(int l, int r) const {
        return subMod(pre[r], mulMod(pre[l], power[r - l]));
    }
};
