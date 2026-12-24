#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "tree-decomposition/elimination.hpp"

// A nice decomposition written in post-order, to be run like a program on a stack.
struct NiceStep {
    enum Kind { LEAF, INTRODUCE, FORGET, JOIN } kind;
    int v;                       // the vertex, for INTRODUCE and FORGET
};

// The program leaves one empty bag on the stack.
vector<NiceStep> makeNice(const TreeDecomposition& td) {
    int m = td.bag.size();
    vector<vector<int>> child(m);
    vector<NiceStep> prog;
    auto change = [&](const vector<int>& from, const vector<int>& to) {
        for (int x : from)
            if (!binary_search(to.begin(), to.end(), x))
                prog.push_back({NiceStep::FORGET, x});
        for (int x : to)
            if (!binary_search(from.begin(), from.end(), x))
                prog.push_back({NiceStep::INTRODUCE, x});
    };
    function<void(int)> build = [&](int i) {      // leaves bag i on the stack
        if (child[i].empty()) {
            prog.push_back({NiceStep::LEAF, -1});
            change({}, td.bag[i]);
        }
        for (int k = 0; k < (int)child[i].size(); k++) {
            build(child[i][k]);
            change(td.bag[child[i][k]], td.bag[i]);
            if (k > 0) prog.push_back({NiceStep::JOIN, -1});
        }
    };
    for (int i = 0; i < m; i++) if (td.parent[i] != -1) child[td.parent[i]].push_back(i);
    prog.push_back({NiceStep::LEAF, -1});
    for (int i = 0; i < m; i++) if (td.parent[i] == -1) {
        build(i);
        change(td.bag[i], {});
        prog.push_back({NiceStep::JOIN, -1});
    }
    return prog;
}
