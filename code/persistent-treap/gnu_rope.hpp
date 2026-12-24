#pragma once
#include <bits/stdc++.h>
using namespace std;

#include <ext/rope>

// A text with a full history, using the rope that comes with GCC.
struct RopeHistory {
    vector<__gnu_cxx::rope<char>> version{__gnu_cxx::rope<char>()};

    // Each edit copies the latest version, which takes O(1), and changes the copy.
    void insert(int pos, const string& s) {
        version.push_back(version.back());
        version.back().insert(pos, s.c_str());
    }
    void erase(int pos, int length) {
        version.push_back(version.back());
        version.back().erase(pos, length);
    }
    string read(int v, int pos, int length) const {
        auto piece = version[v].substr(pos, length);
        return string(piece.begin(), piece.end());
    }
};
