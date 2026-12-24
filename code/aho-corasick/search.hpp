#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "aho-corasick/aho_corasick.hpp"

// How often each word occurs in text. node[i] = value returned by addWord for word i.
vector<long long> countOccurrences(const AhoCorasick& ac, const vector<int>& node,
                                   const string& text) {
    vector<long long> visits(ac.go.size(), 0), result;
    int v = 0;
    for (char ch : text) visits[v = ac.go[v][ch - 'a']]++;
    for (int i = (int)ac.order.size() - 1; i >= 0; i--) {   // deepest nodes first
        int u = ac.order[i];
        visits[ac.fail[u]] += visits[u];
    }
    for (int u : node) result.push_back(visits[u]);
    return result;
}

// Calls report(end, id) for every occurrence, where end is the last position.
template <class F>
void listOccurrences(const AhoCorasick& ac, const string& text, F report) {
    int v = 0;
    for (int i = 0; i < (int)text.size(); i++) {
        v = ac.go[v][text[i] - 'a'];
        for (int u = ac.wordsAt[v].empty() ? ac.out[v] : v; u; u = ac.out[u])
            for (int id : ac.wordsAt[u]) report(i, id);
    }
}
