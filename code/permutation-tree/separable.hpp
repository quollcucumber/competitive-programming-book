#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "permutation-tree/permutation_tree.hpp"

// Can p be built from single elements by repeatedly placing two blocks side by side,
// with all values of one block above all values of the other?
bool isSeparable(const vector<int>& p) {
    PermutationTree tree(p);
    for (auto& v : tree.t)
        if (!v.child.empty() && !v.join) return false;   // a cut node cannot be split
    return true;
}
