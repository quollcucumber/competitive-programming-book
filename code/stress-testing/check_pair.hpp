#pragma once
#include <bits/stdc++.h>
using namespace std;

// The task asks for positions i < j of two numbers with the largest product. Several
// answers can be right, so we test the properties. best comes from the brute force.
string checkPair(const vector<int>& a, int i, int j, long long best) {
    int n = a.size();
    if (i < 0 || j >= n || i >= j) return "bad positions";
    if (1LL * a[i] * a[j] != best) return "not the largest product";
    return "ok";
}
