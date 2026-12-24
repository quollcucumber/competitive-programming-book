#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "automaton.hpp"

using Matrix = vector<vector<long long>>;

Matrix multiply(const Matrix& a, const Matrix& b, long long mod) {
    int n = a.size();
    Matrix c(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) for (int k = 0; k < n; k++) if (a[i][k])
        for (int j = 0; j < n; j++) c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % mod;
    return c;
}

// The same count as countWords, for n up to 10^18. O(states^3 * log n).
long long countLongWords(const Automaton& a, long long n, long long mod) {
    int m = a.next.size();
    Matrix step(m, vector<long long>(m, 0));    // step[s][t] = letters leading from s to t
    for (int s = 0; s < m; s++) for (int to : a.next[s]) step[s][to]++;
    vector<long long> f(m, 0);
    f[0] = 1 % mod;
    for (; n > 0; n >>= 1) {
        if (n & 1) {                            // row vector times matrix: O(states^2)
            vector<long long> g(m, 0);
            for (int s = 0; s < m; s++) for (int t = 0; t < m; t++)
                g[t] = (g[t] + f[s] * step[s][t]) % mod;
            swap(f, g);
        }
        if (n > 1) step = multiply(step, step, mod);
    }
    long long answer = 0;
    for (int s = 0; s < m; s++) if (a.accept[s]) answer += f[s];
    return answer % mod;
}
