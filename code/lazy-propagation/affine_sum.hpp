#pragma once
#include <bits/stdc++.h>
using namespace std;

struct AffineSum {
    struct S { long long sum, len; };
    struct F { long long k, b; };  // x -> k * x + b
    static S e() { return {0, 0}; }
    static S op(const S& a, const S& b) { return {a.sum + b.sum, a.len + b.len}; }
    static F id() { return {1, 0}; }
    static S apply(const F& f, const S& s) { return {f.k * s.sum + f.b * s.len, s.len}; }
    static F compose(const F& newer, const F& older) {
        return {newer.k * older.k, newer.k * older.b + newer.b};
    }
    static F add(long long x) { return {1, x}; }
    static F assign(long long x) { return {0, x}; }
};
