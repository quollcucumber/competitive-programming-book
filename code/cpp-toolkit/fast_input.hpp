#pragma once
#include <bits/stdc++.h>
using namespace std;

// Reads integers from a file in blocks of 64 KB. Do not mix it with cin or scanf.
struct FastInput {
    FILE* file;
    char buf[1 << 16];
    size_t pos = 0, len = 0;
    explicit FastInput(FILE* f = stdin) : file(f) {}

    int nextChar() {  // the next byte, or -1 at the end of the input
        if (pos == len) {
            len = fread(buf, 1, sizeof buf, file);
            pos = 0;
            if (len == 0) return -1;
        }
        return (unsigned char)buf[pos++];
    }

    // Returns false if there is no further number. T must be a signed integer type.
    template <class T> bool read(T& x) {
        int c = nextChar();
        while (c != -1 && c != '-' && (c < '0' || c > '9')) c = nextChar();
        if (c == -1) return false;
        bool negative = c == '-';
        if (negative) c = nextChar();
        x = 0;
        // Building negative numbers downwards also handles the smallest value of T.
        for (; c >= '0' && c <= '9'; c = nextChar())
            x = negative ? x * 10 - (c - '0') : x * 10 + (c - '0');
        return true;
    }
};
