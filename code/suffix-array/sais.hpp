#pragma once
#include <bits/stdc++.h>
using namespace std;

// Suffix array in O(n + K). Letters are in [0, K); s must end with 0, used only there.
vector<int> saisWithSentinel(const vector<int>& s, int K) {
    int n = s.size();
    vector<int> sa(n), start(K + 1), at;
    vector<char> small(n);                           // small[i]: suffix i < suffix i+1
    small[n - 1] = true;
    for (int i = n - 2; i >= 0; i--)
        small[i] = s[i] < s[i + 1] || (s[i] == s[i + 1] && small[i + 1]);
    auto isLms = [&](int i) { return i > 0 && small[i] && !small[i - 1]; };
    for (int c : s) start[c + 1]++;                  // bucket c is [start[c], start[c+1])
    for (int c = 0; c < K; c++) start[c + 1] += start[c];

    auto induce = [&](const vector<int>& lms) {      // lms: LMS positions, assumed order
        fill(sa.begin(), sa.end(), -1);
        at.assign(start.begin() + 1, start.end());   // fill buckets from the back
        for (int k = (int)lms.size() - 1; k >= 0; k--) sa[--at[s[lms[k]]]] = lms[k];
        at.assign(start.begin(), start.end() - 1);   // large suffixes, from the front
        for (int k = 0; k < n; k++) {
            int i = sa[k] - 1;
            if (i >= 0 && !small[i]) sa[at[s[i]]++] = i;
        }
        at.assign(start.begin() + 1, start.end());   // small suffixes, from the back
        for (int k = n - 1; k >= 0; k--) {
            int i = sa[k] - 1;
            if (i >= 0 && small[i]) sa[--at[s[i]]] = i;
        }
    };
    vector<int> lms;
    for (int i = 0; i < n; i++) if (isLms(i)) lms.push_back(i);
    if (lms.empty()) { induce(lms); sa[0] = n - 1; return sa; }   // only when n = 1
    induce(lms);                                     // now LMS *substrings* are sorted

    vector<int> name(n, -1);                         // equal substrings, equal names
    int names = 0, prev = -1;
    for (int i : sa) if (isLms(i)) {
        bool same = prev >= 0;
        for (int d = 0; same; d++) {
            if (s[i + d] != s[prev + d] || small[i + d] != small[prev + d]) same = false;
            else if (d > 0 && isLms(i + d)) break;   // both ended here
        }
        if (!same) names++;
        name[i] = names - 1;
        prev = i;
    }
    vector<int> t, order(lms.size());                // the shorter string of names
    for (int i : lms) t.push_back(name[i]);
    if (names == (int)t.size()) for (int k = 0; k < names; k++) order[t[k]] = lms[k];
    else {
        vector<int> sub = saisWithSentinel(t, names);
        for (int k = 0; k < (int)t.size(); k++) order[k] = lms[sub[k]];
    }
    induce(order);                                   // true order in, true order out
    return sa;
}

vector<int> suffixArrayLinear(const string& s) {
    vector<int> t;
    for (char c : s) t.push_back((unsigned char)c + 1);
    t.push_back(0);
    vector<int> sa = saisWithSentinel(t, 257);
    sa.erase(sa.begin());                            // the empty suffix comes first
    return sa;
}
