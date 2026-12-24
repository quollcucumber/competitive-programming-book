#pragma once
#include <bits/stdc++.h>
using namespace std;

struct MoQuery { int l, r, id; };  // half-open range [l, r)

// Calls add(i) / remove(i) to change the window, and answer(id) when it equals query id.
template <class Add, class Remove, class Answer>
void runMo(int n, vector<MoQuery> qs, Add add, Remove remove, Answer answer) {
    int B = max(1, (int)(n / sqrt(max<size_t>(qs.size(), 1))));
    sort(qs.begin(), qs.end(), [&](const MoQuery& x, const MoQuery& y) {
        int bx = x.l / B, by = y.l / B;
        if (bx != by) return bx < by;
        return bx % 2 == 0 ? x.r < y.r : x.r > y.r;  // odd blocks go right to left
    });
    int l = 0, r = 0;  // the window is [l, r)
    for (const MoQuery& q : qs) {
        while (l > q.l) add(--l);     // grow first, so that l <= r always holds
        while (r < q.r) add(r++);
        while (l < q.l) remove(l++);
        while (r > q.r) remove(--r);
        answer(q.id);
    }
}
