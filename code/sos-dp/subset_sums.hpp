#pragma once
#include <bits/stdc++.h>
using namespace std;

// f has size 2^n and is indexed by masks. Each function works in place in O(n 2^n).

// f[S] becomes the sum of the old f[T] over all subsets T of S.
void subsetSums(vector<long long>& f) {
    for (size_t bit = 1; bit < f.size(); bit *= 2)
        for (size_t S = 0; S < f.size(); S++)
            if (S & bit) f[S] += f[S ^ bit];
}

// f[S] becomes the sum of the old f[T] over all T that contain S.
void supersetSums(vector<long long>& f) {
    for (size_t bit = 1; bit < f.size(); bit *= 2)
        for (size_t S = 0; S < f.size(); S++)
            if (!(S & bit)) f[S] += f[S | bit];
}

// Inverse of subsetSums.
void undoSubsetSums(vector<long long>& f) {
    for (size_t bit = 1; bit < f.size(); bit *= 2)
        for (size_t S = 0; S < f.size(); S++)
            if (S & bit) f[S] -= f[S ^ bit];
}

// Inverse of supersetSums.
void undoSupersetSums(vector<long long>& f) {
    for (size_t bit = 1; bit < f.size(); bit *= 2)
        for (size_t S = 0; S < f.size(); S++)
            if (!(S & bit)) f[S] -= f[S | bit];
}
