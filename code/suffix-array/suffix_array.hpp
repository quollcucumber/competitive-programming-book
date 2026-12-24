#pragma once
#include <bits/stdc++.h>
using namespace std;

// Start positions of the suffixes of s, smallest suffix first. O(n log n).
vector<int> suffixArray(const string& s) {
    int n = s.size(), classes = 256;
    vector<int> sa(n), rnk(n), order(n), next(n), cnt;
    // Stable counting sort: puts the positions of `order` into sa, sorted by rnk.
    auto sortByRank = [&]() {
        cnt.assign(classes, 0);
        for (int i = 0; i < n; i++) cnt[rnk[i]]++;
        for (int c = 1; c < classes; c++) cnt[c] += cnt[c - 1];
        for (int k = n - 1; k >= 0; k--) sa[--cnt[rnk[order[k]]]] = order[k];
    };
    for (int i = 0; i < n; i++) rnk[i] = (unsigned char)s[i], order[i] = i;
    sortByRank();
    for (int len = 1; len < n; len *= 2) {
        // rnk compares the first len letters. List positions by second half:
        int p = 0;
        for (int i = n - len; i < n; i++) order[p++] = i;       // second half is empty
        for (int i : sa) if (i >= len) order[p++] = i - len;    // second half starts at i
        sortByRank();
        auto second = [&](int i) { return i + len < n ? rnk[i + len] : -1; };
        for (int k = 0; k < n; k++) {
            bool same = k > 0 && rnk[sa[k]] == rnk[sa[k - 1]]
                              && second(sa[k]) == second(sa[k - 1]);
            next[sa[k]] = k == 0 ? 0 : next[sa[k - 1]] + !same;
        }
        rnk.swap(next);
        classes = rnk[sa[n - 1]] + 1;
        if (classes == n) break;                                // all ranks differ
    }
    return sa;
}
