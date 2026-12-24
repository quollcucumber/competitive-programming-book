#pragma once
#include <bits/stdc++.h>
using namespace std;

// Needs fails(a) == true. Removes numbers and moves them towards 0 while the failure
// stays. fails must return false for inputs that the problem does not allow.
template <class Fails>
vector<int> shrink(vector<int> a, Fails fails) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t i = 0; i < a.size(); i++) {
            vector<int> b = a;
            b.erase(b.begin() + i);
            if (fails(b)) { a = b; changed = true; i--; }
        }
        for (size_t i = 0; i < a.size(); i++)
            for (int smaller : {0, a[i] / 2, a[i] - (a[i] > 0) + (a[i] < 0)}) {
                vector<int> b = a;
                b[i] = smaller;
                if (b != a && fails(b)) { a = b; changed = true; break; }
            }
    }
    return a;
}
