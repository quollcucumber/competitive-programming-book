#pragma once
#include <bits/stdc++.h>
using namespace std;

// States 0..size-1, start state 0, letters 0..k-1. next[s][c] is always defined.
struct Automaton {
    vector<vector<int>> next;
    vector<bool> accept;
};

// Number of words of length n that end in an accepting state. O(n * states * k).
long long countWords(const Automaton& a, int n, long long mod) {
    int m = a.next.size();
    vector<long long> f(m, 0);              // f[s] = words so far that lead to state s
    f[0] = 1 % mod;
    for (int step = 0; step < n; step++) {
        vector<long long> g(m, 0);
        for (int s = 0; s < m; s++)
            for (int to : a.next[s]) g[to] = (g[to] + f[s]) % mod;
        swap(f, g);
    }
    long long answer = 0;
    for (int s = 0; s < m; s++) if (a.accept[s]) answer += f[s];
    return answer % mod;
}
