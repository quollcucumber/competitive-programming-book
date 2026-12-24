#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "eulerian-paths/euler_trail.hpp"

// Cyclic sequence over the symbols 0..k-1 of length k^len in which every word of
// length len appears exactly once (wrapping around). k >= 1, len >= 1.
vector<int> deBruijn(int k, int len) {
    int words = 1;                             // k^(len-1): one vertex per short word
    for (int i = 1; i < len; i++) words *= k;
    vector<pair<int, int>> edges;
    for (int w = 0; w < words; w++)
        for (int c = 0; c < k; c++)
            edges.push_back({w, (int)(((long long)w * k + c) % words)});
    vector<int> sequence;
    for (int id : eulerTrail(words, edges, true).edges)
        sequence.push_back(id % k);            // edge number is w * k + c
    return sequence;
}
