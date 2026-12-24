#pragma once
#include <bits/stdc++.h>
using namespace std;

struct AhoCorasick {                       // non-empty words over 'a'..'z'
    vector<array<int, 26>> go{{}};         // trie children, later all transitions
    vector<int> fail{0}, out{0}, order;    // order = nodes sorted by depth, no root
    vector<vector<int>> wordsAt{{}};       // ids of the words that end exactly here

    int addWord(const string& w, int id) { // returns the node of w
        int v = 0;
        for (char ch : w) {
            int c = ch - 'a';
            if (!go[v][c]) {
                int fresh = go.size();
                go.push_back({}); wordsAt.push_back({});
                fail.push_back(0); out.push_back(0);
                go[v][c] = fresh;
            }
            v = go[v][c];
        }
        wordsAt[v].push_back(id);
        return v;
    }
    void build() {                         // call once, after the last addWord
        for (int c = 0; c < 26; c++) if (go[0][c]) order.push_back(go[0][c]);
        for (size_t i = 0; i < order.size(); i++) {      // order doubles as the BFS queue
            int v = order[i], f = fail[v];
            out[v] = wordsAt[f].empty() ? out[f] : f;
            for (int c = 0; c < 26; c++) {
                int u = go[v][c];
                if (u) { fail[u] = go[f][c]; order.push_back(u); }
                else go[v][c] = go[f][c];                // fill in the missing edge
            }
        }
    }
};
