#pragma once
#include <bits/stdc++.h>
using namespace std;

// Maximise c[0]x[0] + ... + c[n-1]x[n-1] subject to A x <= b and x >= 0.
// A has m rows and n columns. b may contain negative numbers.
struct Simplex {
    using ld = long double;
    static constexpr ld EPS = 1e-10L;
    enum Status { OPTIMAL, INFEASIBLE, UNBOUNDED };
    int m, n;
    vector<int> basic, nonbasic;   // ids: 0..n-1 are x, n..n+m-1 slacks, -1 the helper x0
    vector<vector<ld>> D;          // rows 0..m-1: constraints, m: objective, m+1: phase 1
    vector<ld> x, y;               // best point, and best dual solution
    ld value = 0;

    Simplex(const vector<vector<ld>>& A, const vector<ld>& b, const vector<ld>& c)
        : m(b.size()), n(c.size()), basic(m), nonbasic(n + 1),
          D(m + 2, vector<ld>(n + 2, 0)), x(n, 0), y(m, 0) {
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) D[i][j] = A[i][j];
            basic[i] = n + i;
            D[i][n] = -1;          // column of x0
            D[i][n + 1] = b[i];    // right-hand side
        }
        for (int j = 0; j < n; j++) nonbasic[j] = j, D[m][j] = -c[j];
        nonbasic[n] = -1;
        D[m + 1][n] = 1;
    }
    void pivot(int r, int s) {     // basic[r] leaves, nonbasic[s] enters
        ld inv = 1 / D[r][s];
        for (int j = 0; j < n + 2; j++) if (j != s) D[r][j] *= inv;
        for (int i = 0; i < m + 2; i++) if (i != r && fabsl(D[i][s]) > 0) {
            for (int j = 0; j < n + 2; j++) if (j != s) D[i][j] -= D[r][j] * D[i][s];
            D[i][s] *= -inv;
        }
        D[r][s] = inv;
        swap(basic[r], nonbasic[s]);
    }
    bool improve(int obj, bool banHelper) {      // false if unbounded
        bool bland = false;
        while (true) {
            int s = -1, r = -1;
            for (int j = 0; j <= n; j++) {
                if ((banHelper && nonbasic[j] == -1) || D[obj][j] > -EPS) continue;
                if (s == -1 || (bland ? nonbasic[j] < nonbasic[s]
                                      : D[obj][j] < D[obj][s])) s = j;
            }
            if (s == -1) return true;            // no variable helps: optimal
            for (int i = 0; i < m; i++) if (D[i][s] > EPS) {
                if (r == -1) { r = i; continue; }
                ld d = D[i][n + 1] / D[i][s] - D[r][n + 1] / D[r][s];
                if (d < -EPS || (d <= EPS && basic[i] < basic[r])) r = i;
            }
            if (r == -1) return false;           // nothing stops the increase
            bland = D[r][n + 1] / D[r][s] <= EPS;  // no progress: play safe next time
            pivot(r, s);
        }
    }
    Status solve() {
        int r = 0;
        for (int i = 1; i < m; i++) if (D[i][n + 1] < D[r][n + 1]) r = i;
        if (m > 0 && D[r][n + 1] < -EPS) {       // the origin is not allowed: phase 1
            pivot(r, n);
            improve(m + 1, false);
            if (D[m + 1][n + 1] < -EPS) return INFEASIBLE;
            for (int i = 0; i < m; i++) if (basic[i] == -1) {   // push x0 out (it is 0)
                int s = 0;
                for (int j = 1; j <= n; j++) if (fabsl(D[i][j]) > fabsl(D[i][s])) s = j;
                pivot(i, s);
            }
        }
        if (!improve(m, true)) return UNBOUNDED;
        for (int i = 0; i < m; i++) if (basic[i] < n) x[basic[i]] = D[i][n + 1];
        for (int j = 0; j <= n; j++) if (nonbasic[j] >= n) y[nonbasic[j] - n] = D[m][j];
        value = D[m][n + 1];
        return OPTIMAL;
    }
};
