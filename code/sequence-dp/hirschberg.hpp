#pragma once
#include <bits/stdc++.h>
using namespace std;

// row[j] = length of the LCS of all of a and the first j letters of b.
vector<int> lcsLastRow(string_view a, string_view b) {
    vector<int> row(b.size() + 1, 0);
    for (char ch : a) {
        int diagonal = 0;
        for (int j = 1; j <= (int)b.size(); j++) {
            int above = row[j];
            row[j] = ch == b[j - 1] ? diagonal + 1 : max(above, row[j - 1]);
            diagonal = above;
        }
    }
    return row;
}

// A longest common subsequence in O(|a| * |b|) time and O(|a| + |b|) memory.
// A string_view is a pointer and a length, so taking a piece copies nothing.
string hirschberg(string_view a, string_view b) {
    int n = a.size(), m = b.size();
    if (n == 0 || m == 0) return "";
    if (n == 1) return b.find(a[0]) == string::npos ? "" : string(a);
    int half = n / 2, cut = 0;
    string_view top = a.substr(0, half), bottom = a.substr(half);
    {
        vector<int> front = lcsLastRow(top, b);
        vector<int> back = lcsLastRow(string(bottom.rbegin(), bottom.rend()),
                                      string(b.rbegin(), b.rend()));
        // front[j] is for b[0..j-1]; back[m-j] is for b[j..m-1]
        for (int j = 1; j <= m; j++)
            if (front[j] + back[m - j] > front[cut] + back[m - cut]) cut = j;
    }  // both rows are freed before the recursion
    return hirschberg(top, b.substr(0, cut)) + hirschberg(bottom, b.substr(cut));
}
