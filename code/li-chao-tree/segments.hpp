#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "li-chao-tree/li_chao.hpp"

// Adds the ability to insert a line that exists only at positions l..r-1 of xs.
struct SegmentLiChao : LiChao {
    using LiChao::LiChao;

    void addSegment(int l, int r, Line f) { addSegment(1, 0, xs.size(), l, r, f); }
    void addSegment(int x, int lo, int hi, int l, int r, Line f) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) { insert(x, lo, hi, f); return; }
        int mid = (lo + hi) / 2;
        addSegment(2 * x, lo, mid, l, r, f);
        addSegment(2 * x + 1, mid, hi, l, r, f);
    }
};
