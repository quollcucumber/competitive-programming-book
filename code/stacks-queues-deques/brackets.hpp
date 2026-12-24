#pragma once
#include <bits/stdc++.h>
using namespace std;

// s contains only the characters ()[]{}.
// Returns partner[i] = position of the bracket matched with s[i],
// or an empty vector if s is not balanced. (For s = "" the result is also empty.)
vector<int> matchBrackets(const string& s) {
    int n = s.size();
    const string opening = "([{", closing = ")]}";
    vector<int> partner(n), open;  // open = stack of positions still waiting
    for (int i = 0; i < n; i++) {
        if (opening.find(s[i]) != string::npos) {
            open.push_back(i);
            continue;
        }
        if (open.empty()) return {};  // nothing to close
        int j = open.back();
        if (opening.find(s[j]) != closing.find(s[i])) return {};  // wrong kind
        open.pop_back();
        partner[i] = j;
        partner[j] = i;
    }
    if (!open.empty()) return {};  // some bracket was never closed
    return partner;
}
