#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sum of min(a[l..r]) over all 0 <= l <= r < n.
// The result must fit in long long; reduce modulo a prime here if the problem asks.
long long sumOfMinima(const vector<long long>& a) {
    int n = a.size();
    vector<int> left(n), right(n, n), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] > a[i]) {
            right[st.back()] = i;  // first smaller element to the right
            st.pop_back();
        }
        left[i] = st.empty() ? -1 : st.back();  // last element <= a[i] to the left
        st.push_back(i);
    }
    long long total = 0;
    for (int i = 0; i < n; i++)
        total += a[i] * (i - left[i]) * (right[i] - i);
    return total;
}
