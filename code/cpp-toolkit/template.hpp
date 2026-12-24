#pragma once
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long sum = accumulate(a.begin(), a.end(), 0LL);
    cout << sum << '\n';
}

// In a real submission this function is called main.
int contestMain() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int tests = 1;
    cin >> tests;  // delete this line if there is only one test
    while (tests--) solve();
    return 0;
}
