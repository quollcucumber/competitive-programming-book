#pragma once
#include <bits/stdc++.h>
using namespace std;

// Suffix automaton of several strings. At most 2 * (total length) states.
struct GeneralSam {
    struct State { int len = 0, link = -1; array<int, 26> next{}; };
    vector<State> st = vector<State>(1);

    // Class of "longest string of p" + c, split off from q = next[p][c] if necessary.
    int target(int p, int c) {
        int q = st[p].next[c];
        if (st[q].len == st[p].len + 1) return q;
        int copy = st.size();
        st.push_back(st[q]);
        st[copy].len = st[p].len + 1;
        st[q].link = copy;
        for (; p != -1 && st[p].next[c] == q; p = st[p].link) st[p].next[c] = copy;
        return copy;
    }
    // `last` holds the string read so far; returns the state after appending c.
    int extend(int last, int c) {
        if (st[last].next[c]) return target(last, c);   // already a known substring
        int cur = st.size(), p = last;
        st.push_back({});
        st[cur].len = st[last].len + 1;
        for (; p != -1 && !st[p].next[c]; p = st[p].link) st[p].next[c] = cur;
        int to = p == -1 ? 0 : target(p, c);            // may reallocate st
        st[cur].link = to;
        return cur;
    }
    void add(const string& s) {
        int last = 0;                                   // every string starts afresh
        for (char ch : s) last = extend(last, ch - 'a');
    }
};

// have[v] = number of given strings that contain the strings of state v.
// O(L sqrt L) in the worst case, where L is the total length.
vector<int> stringsContaining(const GeneralSam& sam, const vector<string>& words) {
    vector<int> have(sam.st.size()), seen(sam.st.size(), -1);
    for (int id = 0; id < (int)words.size(); id++) {
        int v = 0;
        for (char ch : words[id]) {
            v = sam.st[v].next[ch - 'a'];
            for (int u = v; u > 0 && seen[u] != id; u = sam.st[u].link)
                seen[u] = id, have[u]++;
        }
    }
    return have;
}
