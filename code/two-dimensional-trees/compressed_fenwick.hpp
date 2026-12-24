#pragma once
#include <bits/stdc++.h>
using namespace std;

// Point add, rectangle sum. The constructor needs all points that will ever be changed.
struct CompressedFenwick {
    using P = pair<long long, long long>;
    vector<long long> xs;
    vector<vector<long long>> ys, t;      // per outer node: y values, Fenwick tree

    explicit CompressedFenwick(vector<P> pts) {
        for (auto& p : pts) xs.push_back(p.first);
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        ys.resize(xs.size() + 1); t.resize(xs.size() + 1);
        sort(pts.begin(), pts.end(), [](P a, P b) { return a.second < b.second; });
        for (auto [x, y] : pts)           // increasing y, so every list is born sorted
            for (int i = below(xs, x) + 1; i <= (int)xs.size(); i += i & -i)
                if (ys[i].empty() || ys[i].back() != y) ys[i].push_back(y);
        for (size_t i = 0; i < ys.size(); i++) t[i].resize(ys[i].size() + 1);
    }
    // how many elements of the sorted list v are smaller than k
    static int below(const vector<long long>& v, long long k) {
        return lower_bound(v.begin(), v.end(), k) - v.begin();
    }
    void add(long long x, long long y, long long v) {      // (x, y) must be a given point
        for (int i = below(xs, x) + 1; i < (int)t.size(); i += i & -i)
            for (int j = below(ys[i], y) + 1; j < (int)t[i].size(); j += j & -j)
                t[i][j] += v;
    }
    long long prefix(long long x, long long y) const {     // points with X < x and Y < y
        long long s = 0;
        for (int i = below(xs, x); i > 0; i -= i & -i)
            for (int j = below(ys[i], y); j > 0; j -= j & -j) s += t[i][j];
        return s;
    }
    long long sum(long long x1, long long x2, long long y1, long long y2) const {
        return prefix(x2, y2) - prefix(x1, y2) - prefix(x2, y1) + prefix(x1, y1);
    }
};
