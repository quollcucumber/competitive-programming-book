#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "aho-corasick/aho_corasick.hpp"

// For each query (x, y): how many times words[x] occurs in words[y].
vector<int> occurrencesInWords(const vector<string>& words,
                               const vector<pair<int, int>>& queries) {
    AhoCorasick ac;
    vector<int> node;
    for (int i = 0; i < (int)words.size(); i++) node.push_back(ac.addWord(words[i], i));
    ac.build();
    int S = ac.go.size();

    // Subtree of v in the failure tree = positions tin[v] .. tin[v]+size[v]-1.
    vector<int> size(S, 1), tin(S, 0), used(S, 1);
    for (int i = S - 2; i >= 0; i--) size[ac.fail[ac.order[i]]] += size[ac.order[i]];
    for (int v : ac.order) {               // a parent is handled before its children
        int f = ac.fail[v];
        tin[v] = tin[f] + used[f];
        used[f] += size[v];
    }
    vector<int> bit(S + 1, 0);
    auto add = [&](int i, int d) { for (i++; i <= S; i += i & -i) bit[i] += d; };
    auto sum = [&](int i) { int r = 0; for (; i; i -= i & -i) r += bit[i]; return r; };

    vector<vector<int>> asked(words.size());
    for (int q = 0; q < (int)queries.size(); q++) asked[queries[q].second].push_back(q);
    vector<int> answer(queries.size());
    for (int y = 0; y < (int)words.size(); y++) {
        int v = 0;
        for (char ch : words[y]) add(tin[v = ac.go[v][ch - 'a']], 1);
        for (int q : asked[y]) {
            int x = node[queries[q].first];
            answer[q] = sum(tin[x] + size[x]) - sum(tin[x]);
        }
        v = 0;
        for (char ch : words[y]) add(tin[v = ac.go[v][ch - 'a']], -1);   // undo
    }
    return answer;
}
