#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sorts a[l..r). Call quickSort(a, 0, a.size()). Expected O(n log n). Not stable.
void quickSort(vector<int>& a, int l, int r) {
    static mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    while (r - l > 1) {
        int pivot = a[l + rng() % (r - l)];
        int lt = l, i = l, gt = r;
        // a[l..lt) < pivot,  a[lt..i) == pivot,  a[i..gt) unknown,  a[gt..r) > pivot
        while (i < gt) {
            if (a[i] < pivot) swap(a[i++], a[lt++]);
            else if (a[i] > pivot) swap(a[i], a[--gt]);   // new a[i] is unknown
            else i++;
        }
        // recurse into the smaller side and loop on the larger: depth <= log2(n)
        if (lt - l < r - gt) quickSort(a, l, lt), l = gt;
        else quickSort(a, gt, r), r = lt;
    }
}
