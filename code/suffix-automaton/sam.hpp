#pragma once
#include <bits/stdc++.h>
using namespace std;

// Letters 'a'..'z'. At most 2n states. State 0 is the empty string.
struct SuffixAutomaton {
    struct State {
        int len = 0, link = -1;     // longest string of the class; suffix link
        int firstEnd = -1;          // smallest end position (inclusive, 0-based)
        bool clone = false;
        array<int, 26> next{};      // 0 = no edge (no edge ever leads to state 0)
    };
    vector<State> st = vector<State>(1);
    int last = 0;                   // state of the whole string so far

    SuffixAutomaton(const string& s = "") {
        st.reserve(2 * s.size() + 2);
        for (char ch : s) extend(ch);
    }
    void extend(char ch) {
        int c = ch - 'a', cur = st.size();
        st.push_back({});
        st[cur].len = st[last].len + 1;
        st[cur].firstEnd = st[cur].len - 1;
        int p = last;
        last = cur;
        for (; p != -1 && !st[p].next[c]; p = st[p].link) st[p].next[c] = cur;
        if (p == -1) { st[cur].link = 0; return; }           // c is a new letter
        int q = st[p].next[c];
        if (st[q].len == st[p].len + 1) { st[cur].link = q; return; }
        int copy = st.size();                                // split the class of q
        st.push_back(st[q]);                                 // same edges, link, firstEnd
        st[copy].len = st[p].len + 1;
        st[copy].clone = true;
        st[q].link = st[cur].link = copy;
        for (; p != -1 && st[p].next[c] == q; p = st[p].link) st[p].next[c] = copy;
    }
    // State containing w, or -1 if w is not a substring.
    int find(const string& w) const {
        int v = 0;
        for (char ch : w) if (!(v = st[v].next[ch - 'a'])) return -1;
        return v;
    }
};
