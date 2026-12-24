#pragma once
#include <bits/stdc++.h>
using namespace std;

// Each works in place on a[1..n] in O(n log log n); a[0] is ignored.
vector<int> primesUpTo(int n) {
    vector<int> ps;
    vector<bool> comp(n + 1, false);
    for (int i = 2; i <= n; i++) {
        if (comp[i]) continue;
        ps.push_back(i);
        for (long long j = (long long)i * i; j <= n; j += i) comp[j] = true;
    }
    return ps;
}
template <class T> void sumOverMultiples(vector<T>& a) {      // new a[d] = sum a[kd]
    int n = (int)a.size() - 1;
    for (int p : primesUpTo(n))
        for (int i = n / p; i >= 1; i--) a[i] += a[i * p];
}
template <class T> void undoMultiples(vector<T>& a) {
    int n = (int)a.size() - 1;
    for (int p : primesUpTo(n))
        for (int i = 1; i * (long long)p <= n; i++) a[i] -= a[i * p];
}
template <class T> void sumOverDivisors(vector<T>& a) {       // new a[m] = sum a[d], d|m
    int n = (int)a.size() - 1;
    for (int p : primesUpTo(n))
        for (int i = 1; i * (long long)p <= n; i++) a[i * p] += a[i];
}
template <class T> void undoDivisors(vector<T>& a) {
    int n = (int)a.size() - 1;
    for (int p : primesUpTo(n))
        for (int i = n / p; i >= 1; i--) a[i * p] -= a[i];
}
