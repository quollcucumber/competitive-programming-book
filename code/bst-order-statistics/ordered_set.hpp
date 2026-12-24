#pragma once
#include <bits/stdc++.h>
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

template <class T>
using OrderedSet = __gnu_pbds::tree<T, __gnu_pbds::null_type, less<T>,
                                    __gnu_pbds::rb_tree_tag,
                                    __gnu_pbds::tree_order_statistics_node_update>;

// Allows equal keys by giving each inserted copy its own ticket number.
struct OrderedMultiset {
    OrderedSet<pair<long long, int>> s;
    int ticket = 0;

    void insert(long long x) { s.insert({x, ticket++}); }
    void erase(long long x) {  // one copy, if present
        auto it = s.lower_bound({x, 0});
        if (it != s.end() && it->first == x) s.erase(it);
    }
    int countLess(long long x) const { return s.order_of_key({x, 0}); }
    long long kth(int k) const { return s.find_by_order(k)->first; }  // 0-based
    int size() const { return s.size(); }
};
