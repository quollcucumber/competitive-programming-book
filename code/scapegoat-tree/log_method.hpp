#pragma once
#include <bits/stdc++.h>
using namespace std;

// Static structure: total distance |x - s| from x to all stored numbers s.
struct DistanceSum {
    vector<long long> v, prefix;  // sorted values; prefix[i] = v[0] + ... + v[i-1]
    explicit DistanceSum(vector<long long> sorted) : v(move(sorted)), prefix(v.size() + 1) {
        for (size_t i = 0; i < v.size(); i++) prefix[i + 1] = prefix[i] + v[i];
    }
    long long query(long long x) const {
        long long k = lower_bound(v.begin(), v.end(), x) - v.begin(), m = v.size();
        return (k * x - prefix[k]) + (prefix[m] - prefix[k] - (m - k) * x);
    }
};

// The same queries, but numbers can be inserted at any time.
struct GrowingDistanceSum {
    vector<optional<DistanceSum>> level;  // level[i] is empty or holds exactly 2^i numbers

    void insert(long long x) {
        vector<long long> carry{x};
        size_t i = 0;
        for (; i < level.size() && level[i]; i++) {
            vector<long long> merged;
            merge(carry.begin(), carry.end(), level[i]->v.begin(), level[i]->v.end(),
                  back_inserter(merged));
            carry = move(merged);
            level[i].reset();
        }
        if (i == level.size()) level.emplace_back();
        level[i].emplace(move(carry));  // the only structure that gets built
    }
    long long query(long long x) const {
        long long answer = 0;
        for (const auto& part : level) if (part) answer += part->query(x);
        return answer;
    }
};
