#pragma once
#include <bits/stdc++.h>
using namespace std;

// Bars of width 1 and heights h[i] >= 0 standing side by side.
// Largest area of a rectangle that fits under the skyline.
long long largestRectangle(const vector<long long>& h) {
    int n = h.size();
    long long best = 0;
    vector<int> st;  // positions, heights strictly increasing from bottom to top
    for (int i = 0; i <= n; i++) {
        long long cur = i < n ? h[i] : -1;  // the final -1 forces everything out
        while (!st.empty() && h[st.back()] >= cur) {
            long long height = h[st.back()];
            st.pop_back();
            int left = st.empty() ? -1 : st.back();
            best = max(best, height * (i - left - 1));  // columns left+1 .. i-1
        }
        st.push_back(i);
    }
    return best;
}
