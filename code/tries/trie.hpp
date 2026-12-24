#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Trie {                              // words of letters 'a'..'z'
    struct Node {
        array<int, 26> child{};            // 0 means "no child": nobody points to the root
        int through = 0, ends = 0;         // words passing through or ending here
    };
    vector<Node> t{1};                     // t[0] is the root

    void insert(const string& w) {
        int v = 0;
        t[0].through++;
        for (char ch : w) {
            int c = ch - 'a';
            if (!t[v].child[c]) {
                int fresh = t.size();      // push_back may move t, so finish it first
                t.push_back({});
                t[v].child[c] = fresh;
            }
            v = t[v].child[c];
            t[v].through++;
        }
        t[v].ends++;
    }
    // Node for the string w, or -1 if no word present starts with w.
    int find(const string& w) const {
        int v = 0;
        for (char ch : w) {
            v = t[v].child[ch - 'a'];
            if (!v || t[v].through == 0) return -1;
        }
        return v;
    }
    int countWord(const string& w) const {
        int v = find(w);
        return v < 0 ? 0 : t[v].ends;
    }
    int countPrefix(const string& w) const {
        int v = find(w);
        return v < 0 ? 0 : t[v].through;
    }

    void erase(const string& w) {          // w must be present
        int v = 0;
        t[0].through--;
        for (char ch : w) t[v = t[v].child[ch - 'a']].through--;
        t[v].ends--;
    }
};
