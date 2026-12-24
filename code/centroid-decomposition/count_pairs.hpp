#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "centroid-decomposition/centroid.hpp"

// Number of pairs of distances with d[i] + d[j] <= limit, i < j.
long long pairsWithin(vector<long long>& d, long long limit) {
    sort(d.begin(), d.end());
    long long count = 0;
    int l = 0, r = (int)d.size() - 1;
    while (l < r) {
        if (d[l] + d[r] <= limit) count += r - l, l++;   // l fits with l+1, ..., r
        else r--;
    }
    return count;
}

// Number of unordered pairs of different vertices at distance <= limit. Lengths >= 0.
long long countClosePairs(const WeightedTree& adj, long long limit) {
    long long answer = 0;
    centroidDecompose(adj, [&](int, auto& parts) {
        vector<long long> all = {0};                     // the centroid itself
        for (auto& part : parts) {
            vector<long long> one;
            for (auto [v, d] : part) one.push_back(d);
            all.insert(all.end(), one.begin(), one.end());
            answer -= pairsWithin(one, limit);           // both ends in the same piece
        }
        answer += pairsWithin(all, limit);
    });
    return answer;
}
