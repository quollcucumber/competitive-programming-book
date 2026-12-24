#pragma once
#include <bits/stdc++.h>
using namespace std;

// Range add; query the minimum and how many positions attain it.
struct AddMinCount {
    struct S { long long mn, cnt; };
    using F = long long;
    static S e() { return {LLONG_MAX, 0}; }  // no elements at all
    static S op(const S& a, const S& b) {
        if (a.mn != b.mn) return a.mn < b.mn ? a : b;
        return {a.mn, a.cnt + b.cnt};
    }
    static F id() { return 0; }
    static S apply(F x, const S& s) { return s.cnt ? S{s.mn + x, s.cnt} : s; }
    static F compose(F newer, F older) { return newer + older; }
};
