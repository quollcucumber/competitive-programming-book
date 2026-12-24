#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Point3 { int a, b, c; };

// For each i, the number of j != i with a[j] <= a[i], b[j] <= b[i] and c[j] <= c[i].
// Any int values are allowed; c is compressed inside.
vector<int> countDominated(const vector<Point3>& pts) {
    int n = pts.size();
    vector<int> cs;
    for (auto& p : pts) cs.push_back(p.c);
    sort(cs.begin(), cs.end());
    cs.erase(unique(cs.begin(), cs.end()), cs.end());
    vector<int> tree(cs.size() + 1, 0);  // Fenwick tree over the ranks of c, 1-based
    auto add = [&](int i, int v) {
        for (; i < (int)tree.size(); i += i & -i) tree[i] += v;
    };
    auto sum = [&](int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    };

    struct Item { int a, b, c, id; };  // c is a rank from here on
    vector<Item> v(n);
    for (int i = 0; i < n; i++) {
        int rank = lower_bound(cs.begin(), cs.end(), pts[i].c) - cs.begin() + 1;
        v[i] = {pts[i].a, pts[i].b, rank, i};
    }
    auto key = [](const Item& p) { return make_tuple(p.a, p.b, p.c); };
    sort(v.begin(), v.end(), [&](auto& p, auto& q) { return key(p) < key(q); });

    vector<int> ans(n, 0);
    for (int i = n - 2; i >= 0; i--)  // equal points: the later copies are missed below
        if (key(v[i]) == key(v[i + 1])) ans[v[i].id] = ans[v[i + 1].id] + 1;

    auto byB = [](const Item& p, const Item& q) { return p.b < q.b; };
    auto solve = [&](auto&& self, int l, int r) -> void {  // leaves v[l..r) sorted by b
        if (r - l < 2) return;
        int m = (l + r) / 2, i = l;
        self(self, l, m);
        self(self, m, r);
        for (int j = m; j < r; j++) {
            for (; i < m && v[i].b <= v[j].b; i++) add(v[i].c, 1);
            ans[v[j].id] += sum(v[j].c);
        }
        while (i > l) add(v[--i].c, -1);  // undo, do not clear the whole tree
        inplace_merge(v.begin() + l, v.begin() + m, v.begin() + r, byB);
    };
    solve(solve, 0, n);
    return ans;
}
