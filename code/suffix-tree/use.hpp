#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "suffix-tree/ukkonen.hpp"

// Number of occurrences of p: walk down, then count leaves below. No '$' in p.
struct OccurrenceCounter {
    const SuffixTree& T;
    vector<int> leaves;
    OccurrenceCounter(const SuffixTree& tree) : T(tree), leaves(tree.t.size()) {
        vector<int> order = {0};                     // parents before children
        for (int k = 0; k < (int)order.size(); k++)
            for (int c : T.t[order[k]].next) if (c) order.push_back(c);
        for (int k = (int)order.size() - 1; k >= 0; k--) {
            int v = order[k];
            if (T.t[v].r == SuffixTree::OPEN) leaves[v] = 1;
            for (int c : T.t[v].next) if (c) leaves[v] += leaves[c];
        }
    }
    int count(const string& p) const {
        int v = 0, at = 0;                           // at = next letter on the edge into v
        for (char c : p) {
            if (at == (v ? T.edgeLength(v) : 0)) {
                v = T.t[v].next[SuffixTree::id(c)], at = 0;
                if (!v) return 0;
            } else if (T.s[T.t[v].l + at] != c) return 0;
            at++;
        }
        return leaves[v];
    }
};

// Suffix array of the text without '$', by visiting the leaves from left to right.
vector<int> suffixArrayFromTree(const SuffixTree& T) {
    vector<int> sa;
    vector<pair<int, int>> stk = {{0, 0}};           // (node, depth in letters)
    while (!stk.empty()) {
        auto [v, d] = stk.back();
        stk.pop_back();
        if (T.t[v].r == SuffixTree::OPEN) sa.push_back((int)T.s.size() - d);
        for (int c = 26; c >= 0; c--)                // pushed last = visited first
            if (int u = T.t[v].next[c]) stk.push_back({u, d + T.edgeLength(u)});
    }
    sa.erase(sa.begin());                            // the suffix "$"
    return sa;
}
