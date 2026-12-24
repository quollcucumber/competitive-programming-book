#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "polynomial-operations/division.hpp"

struct ProductTree {
    vector<ll> xs;                               // the points, in [0, MOD)
    vector<Poly> node;                           // node[v] = product of (x - xs[i]) in v
    ProductTree(const vector<ll>& points) : xs(points), node(4 * points.size() + 1) {
        if (!xs.empty()) build(1, 0, xs.size());
    }
    void build(int v, int l, int r) {            // half-open range [l, r)
        if (r - l == 1) { node[v] = {(MOD - xs[l]) % MOD, 1}; return; }
        int m = (l + r) / 2;
        build(2 * v, l, m);
        build(2 * v + 1, m, r);
        node[v] = multiply(node[2 * v], node[2 * v + 1]);
    }
    void descend(int v, int l, int r, const Poly& f, vector<ll>& out) {
        Poly rem = divide(f, node[v]).second;    // same values as f on xs[l..r-1]
        if (r - l <= 64) {                       // small: Horner's rule for each point
            for (int i = l; i < r; i++)
                for (int j = (int)rem.size() - 1; j >= 0; j--)
                    out[i] = (out[i] * xs[i] + rem[j]) % MOD;
            return;
        }
        int m = (l + r) / 2;
        descend(2 * v, l, m, rem, out);
        descend(2 * v + 1, m, r, rem, out);
    }
    vector<ll> evaluate(const Poly& f) {         // f(xs[i]) for every i
        vector<ll> out(xs.size());
        if (!xs.empty()) descend(1, 0, xs.size(), f, out);
        return out;
    }

    // Sum over i of c[i] * (product of (x - xs[j]) over j != i in the node's range).
    Poly combine(int v, int l, int r, const vector<ll>& c) {
        if (r - l == 1) return {c[l]};
        int m = (l + r) / 2;
        Poly p = multiply(combine(2 * v, l, m, c), node[2 * v + 1]);
        Poly q = multiply(combine(2 * v + 1, m, r, c), node[2 * v]);
        for (size_t i = 0; i < p.size(); i++) p[i] = (p[i] + q[i]) % MOD;
        return p;
    }
    Poly interpolate(const vector<ll>& ys) {     // needs distinct xs; degree < xs.size()
        if (xs.empty()) return {};
        Poly d;                                  // derivative of the full product
        for (size_t i = 1; i < node[1].size(); i++) d.push_back(node[1][i] * i % MOD);
        vector<ll> c = evaluate(d);
        for (size_t i = 0; i < c.size(); i++) c[i] = ys[i] * power(c[i], MOD - 2) % MOD;
        return combine(1, 0, xs.size(), c);
    }
};
