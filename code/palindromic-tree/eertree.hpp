#pragma once
#include <bits/stdc++.h>
using namespace std;

// Letters 'a'..'z'. One node per different palindrome, plus two roots.
struct Eertree {
    string s;
    vector<array<int, 26>> next;                // 0 = no edge
    vector<int> len, link, cnt;
    int last = 1;                               // longest palindromic suffix of s

    Eertree() : next(2), len{-1, 0}, link{0, 0}, cnt(2) {}

    // First palindrome on the chain from v that can be extended by s.back().
    int fit(int v) const {
        int i = (int)s.size() - 1;
        while (i - len[v] - 1 < 0 || s[i - len[v] - 1] != s[i]) v = link[v];
        return v;
    }
    // Appends ch. Returns true if a palindrome appeared for the first time.
    bool add(char ch) {
        s += ch;
        int c = ch - 'a', v = fit(last);
        bool fresh = !next[v][c];
        if (fresh) {
            int lnk = v == 0 ? 1 : next[fit(link[v])][c];
            next.push_back({});
            len.push_back(len[v] + 2);
            link.push_back(lnk);
            cnt.push_back(0);
            next[v][c] = (int)len.size() - 1;   // set this after lnk was looked up
        }
        last = next[v][c];
        cnt[last]++;                            // times it was the longest suffix
        return fresh;
    }
    // Number of occurrences of every node's palindrome. O(number of nodes).
    vector<long long> occurrences() const {
        vector<long long> occ(cnt.begin(), cnt.end());
        for (int v = (int)len.size() - 1; v >= 2; v--) occ[link[v]] += occ[v];
        occ[0] = occ[1] = 0;
        return occ;
    }
};
