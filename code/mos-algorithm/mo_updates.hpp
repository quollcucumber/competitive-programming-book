#pragma once
#include <bits/stdc++.h>
using namespace std;

struct TimedQuery { int l, r, time, id; };  // [l, r) after the first `time` updates
struct Change { int pos, value; };          // a[pos] = value

// Number of different values, with assignments between queries.
// Needs every value, including those assigned later, to be in [0, values).
vector<int> distinctWithUpdates(vector<int> a, vector<TimedQuery> qs,
                                vector<Change> changes, int values) {
    int n = a.size(), B = max(1, (int)cbrt((double)n * n));
    sort(qs.begin(), qs.end(), [&](const TimedQuery& x, const TimedQuery& y) {
        return make_tuple(x.l / B, x.r / B, x.time) < make_tuple(y.l / B, y.r / B, y.time);
    });
    vector<int> cnt(values, 0), ans(qs.size());
    int distinct = 0, l = 0, r = 0, time = 0;
    auto add = [&](int v) { if (cnt[v]++ == 0) distinct++; };
    auto remove = [&](int v) { if (--cnt[v] == 0) distinct--; };
    auto toggle = [&](Change& c) {  // does the change, or undoes it the next time
        if (l <= c.pos && c.pos < r) { remove(a[c.pos]); add(c.value); }
        swap(a[c.pos], c.value);
    };
    for (const TimedQuery& q : qs) {
        while (time < q.time) toggle(changes[time++]);
        while (time > q.time) toggle(changes[--time]);
        while (l > q.l) add(a[--l]);
        while (r < q.r) add(a[r++]);
        while (l < q.l) remove(a[l++]);
        while (r > q.r) remove(a[--r]);
        ans[q.id] = distinct;
    }
    return ans;
}
