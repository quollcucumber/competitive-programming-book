#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "suffix-automaton/sam.hpp"

// States ordered by len, so every link goes to an earlier entry. Counting sort, O(n).
vector<int> statesByLength(const SuffixAutomaton& sam) {
    int longest = 0;
    for (auto& v : sam.st) longest = max(longest, v.len);
    vector<int> cnt(longest + 2), order(sam.st.size());
    for (auto& v : sam.st) cnt[v.len + 1]++;
    for (int l = 0; l <= longest; l++) cnt[l + 1] += cnt[l];
    for (int v = 0; v < (int)sam.st.size(); v++) order[cnt[sam.st[v].len]++] = v;
    return order;
}

// occ[v] = number of occurrences of each string in the class of v (v > 0).
vector<long long> occurrenceCounts(const SuffixAutomaton& sam) {
    vector<int> order = statesByLength(sam);
    vector<long long> occ(sam.st.size());
    for (int k = (int)order.size() - 1; k > 0; k--) {
        int v = order[k];
        occ[v] += !sam.st[v].clone;          // the prefix that created v ends here
        occ[sam.st[v].link] += occ[v];
    }
    return occ;
}

long long distinctSubstrings(const SuffixAutomaton& sam) {
    long long total = 0;
    for (int v = 1; v < (int)sam.st.size(); v++)
        total += sam.st[v].len - sam.st[sam.st[v].link].len;
    return total;
}
