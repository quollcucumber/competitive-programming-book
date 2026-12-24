#pragma once
#include <bits/stdc++.h>
using namespace std;

// A changing set of distinct integers that always knows its smallest gap
// between two neighbours in sorted order.
struct GapSet {
    set<long long> s;
    multiset<long long> gaps;

    void insert(long long x) {
        auto [it, isNew] = s.insert(x);
        if (!isNew) return;
        auto after = next(it);
        bool hasLeft = it != s.begin(), hasRight = after != s.end();
        if (hasLeft) gaps.insert(x - *prev(it));
        if (hasRight) gaps.insert(*after - x);
        if (hasLeft && hasRight) gaps.erase(gaps.find(*after - *prev(it)));  // one copy
    }
    void erase(long long x) {
        auto it = s.find(x);
        if (it == s.end()) return;
        auto after = next(it);
        bool hasLeft = it != s.begin(), hasRight = after != s.end();
        if (hasLeft) gaps.erase(gaps.find(x - *prev(it)));
        if (hasRight) gaps.erase(gaps.find(*after - x));
        if (hasLeft && hasRight) gaps.insert(*after - *prev(it));
        s.erase(it);
    }
    long long smallestGap() const {  // -1 if there are fewer than two numbers
        return gaps.empty() ? -1 : *gaps.begin();
    }
};
