#pragma once
#include <bits/stdc++.h>
using namespace std;

// next[i] = first position j > i with a[j] > a[i], or n if there is none.
vector<int> nextGreater(const vector<long long>& a) {
    int n = a.size();
    vector<int> next(n, n), waiting;  // positions still without an answer
    for (int i = 0; i < n; i++) {
        while (!waiting.empty() && a[waiting.back()] < a[i]) {
            next[waiting.back()] = i;
            waiting.pop_back();
        }
        waiting.push_back(i);
    }
    return next;
}
