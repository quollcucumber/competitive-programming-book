#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "delaunay-voronoi/incircle.hpp"

// Delaunay triangulation of distinct points, coordinates up to 1e9. O(n log n).
// Edge e goes from to[e ^ 1] to to[e]. The edges out of one point form a ring:
// nxt[e] is the next one anticlockwise, prv[e] the next one clockwise.
struct Delaunay {
    vector<Pt> p;
    vector<int> to, nxt, prv, first;        // first[v]: some edge out of v, or -1

    int newEdge(int u, int v) {             // both ends start as rings of one edge
        int e = to.size();
        to.insert(to.end(), {v, u});
        nxt.insert(nxt.end(), {e, e + 1});
        prv.insert(prv.end(), {e, e + 1});
        return e;
    }
    void putAfter(int e, int f) {           // f becomes the next edge after e
        nxt[f] = nxt[e], prv[nxt[e]] = f;
        nxt[e] = f, prv[f] = e;
    }
    void unlink(int e) { nxt[prv[e]] = nxt[e], prv[nxt[e]] = prv[e], to[e] = -1; }
    ll side(int u, int v, int w) { return area2(p[u], p[v], p[w]); }

    // Works on p[l..r-1]. Returns the anticlockwise hull edges that leave
    // the leftmost and the rightmost point.
    pair<int, int> solve(int l, int r) {
        if (r - l <= 3) {
            int e = newEdge(l, l + 1);
            if (r - l == 2) return {e, e ^ 1};
            int f = newEdge(l + 1, l + 2);
            putAfter(e ^ 1, f);
            ll s = side(l, l + 1, l + 2);
            if (s == 0) return {e, f ^ 1};
            int g = newEdge(l + 2, l);
            putAfter(f ^ 1, g), putAfter(e, g ^ 1);
            return s > 0 ? pair{e, g} : pair{g ^ 1, f ^ 1};
        }
        int m = (l + r) / 2;
        auto [outL, a] = solve(l, m);
        auto [b, outR] = solve(m, r);
        while (true) {                      // slide down to the lowest connection
            int u = to[a ^ 1], v = to[b ^ 1];
            if (side(u, v, to[prv[a]]) < 0) a = prv[a] ^ 1;
            else if (side(u, v, to[b]) < 0) b = nxt[b ^ 1];
            else break;
        }
        int u = to[a ^ 1], v = to[b ^ 1], base = newEdge(u, v);
        putAfter(prv[a], base), putAfter(prv[b], base ^ 1);
        if (u == l) outL = base;
        while (true) {                      // base goes from u (left) to v (right)
            auto above = [&](int e) { return side(u, v, to[e]) > 0; };
            auto beats = [&](int e, int f) {        // e ends inside circle(u, v, end of f)?
                return above(e) && inCircle(p[u], p[v], p[to[f]], p[to[e]]);
            };
            int c = nxt[base], d = prv[base ^ 1];
            if (above(c)) while (beats(nxt[c], c)) {
                int t = nxt[c];
                unlink(c), unlink(c ^ 1);
                c = t;
            }
            if (above(d)) while (beats(prv[d], d)) {
                int t = prv[d];
                unlink(d), unlink(d ^ 1);
                d = t;
            }
            if (!above(c) && !above(d)) break;
            if (!above(c) || (above(d) && beats(d, c))) {
                int e = newEdge(u, to[d]);
                putAfter(base, e), putAfter(prv[d ^ 1], e ^ 1);
                v = to[d], base = e;
            } else {
                int e = newEdge(to[c], v);
                putAfter(c ^ 1, e), putAfter(prv[base ^ 1], e ^ 1);
                u = to[c], base = e;
            }
        }
        if (v == r - 1) outR = base ^ 1;
        return {outL, outR};
    }

    // Sorts the points: all indices refer to the sorted order in p.
    Delaunay(vector<Pt> pts) : p(pts), first(pts.size(), -1) {
        sort(p.begin(), p.end(), [](Pt a, Pt b) {
            return pair(a.x, a.y) < pair(b.x, b.y);
        });
        if (p.size() >= 2) solve(0, p.size());
        for (size_t e = 0; e < to.size(); e++)
            if (to[e] >= 0) first[to[e ^ 1]] = e;
    }
    vector<pair<int, int>> edges() const {
        vector<pair<int, int>> res;
        for (size_t e = 0; e < to.size(); e += 2)
            if (to[e] >= 0) res.push_back({to[e ^ 1], to[e]});
        return res;
    }
};
