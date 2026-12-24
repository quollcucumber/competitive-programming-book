#include "gcd-euclid/gcd.hpp"
#include "gcd-euclid/ext_gcd.hpp"
#include "gcd-euclid/diophantine.hpp"
#include "gcd-euclid/count_in_box.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

void checkExt(ll a, ll b) {
    Bezout s = extGcd(a, b);
    CHECK(s.g == __gcd(a, b));
    CHECK((__int128)a * s.x + (__int128)b * s.y == s.g);
    if (a > 0 && b > 0) CHECK(llabs(s.x) <= b / s.g && llabs(s.y) <= a / s.g);
}

int main() {
    mt19937_64 rng(1);
    for (ll a = 0; a <= 300; a++) for (ll b = 0; b <= 300; b++) {
        ll g = 0;
        for (ll d = 1; d <= max(a, b); d++) if (a % d == 0 && b % d == 0) g = d;
        CHECK(gcdOf(a, b) == g);
        checkExt(a, b);
        if (a && b) {
            ll l = a;
            while (l % b) l += a;
            CHECK(lcmOf(a, b) == l);
        } else CHECK(lcmOf(a, b) == 0);
    }
    // Lame: k division steps with a > b >= 1 need b >= F(k+1).
    vector<ll> f = {0, 1};
    while (f.back() < 1000000) f.push_back(f[f.size() - 1] + f[f.size() - 2]);
    for (ll a = 1; a <= 1500; a++) for (ll b = 1; b < a; b++) {
        int k = 0;
        for (ll x = a, y = b; y; k++) { ll r = x % y; x = y; y = r; }
        CHECK(b >= f[k + 1] && a >= f[k + 2]);
    }
    for (int it = 0; it < 300000; it++) {
        ll a = rng() % 1000000000000000000 >> rng() % 40, b = rng() % 1000000000000000000 >> rng() % 40;
        checkExt(a, b);
        CHECK(gcdOf(a, b) == __gcd(a, b));
    }
    checkExt(LLONG_MAX, LLONG_MAX - 1);
    checkExt(7540113804746346429, 4660046610375530309);  // consecutive Fibonacci numbers

    for (ll a = -7; a <= 7; a++) for (ll b = -7; b <= 7; b++) if (a || b) for (ll c = -25; c <= 25; c++) {
        Solutions s = solveLinear(a, b, c);
        set<pair<ll, ll>> want, got;
        for (ll x = -30; x <= 30; x++) for (ll y = -30; y <= 30; y++)
            if (a * x + b * y == c) want.insert({x, y});
        if (!s.any) { CHECK(want.empty()); }
        else {
            CHECK(a * s.x + b * s.y == c);
            if (b) CHECK(s.x >= 0 && s.x < max(1LL, llabs(s.dx)));
            for (ll k = -200; k <= 200; k++) {
                ll x = s.x + k * s.dx, y = s.y + k * s.dy;
                if (llabs(x) <= 30 && llabs(y) <= 30) got.insert({x, y});
            }
            CHECK(want == got);
        }
        for (int it = 0; it < 6; it++) {
            ll xl = (ll)(rng() % 41) - 20, xh = xl + (ll)(rng() % 25) - 2;
            ll yl = (ll)(rng() % 41) - 20, yh = yl + (ll)(rng() % 25) - 2;
            ll n = 0;
            for (ll x = xl; x <= xh; x++) for (ll y = yl; y <= yh; y++) n += a * x + b * y == c;
            CHECK(countInBox(a, b, c, xl, xh, yl, yh) == n);
        }
    }
    const ll B = 1000000000000000000;
    for (int it = 0; it < 200000; it++) {
        ll a = (ll)(rng() % (2 * B + 1)) - B, b = (ll)(rng() % (2 * B + 1)) - B, c = (ll)(rng() % (2 * B + 1)) - B;
        if (!a || !b) continue;
        Solutions s = solveLinear(a, b, c);
        CHECK(s.any == (c % __gcd(llabs(a), llabs(b)) == 0));
        if (s.any) CHECK((__int128)a * s.x + (__int128)b * s.y == c);
        countInBox(a, b, c, -B, B, -B, B);
    }
    CHECK(countInBox(1, 1, 0, -B, B, -B, B) == 2 * B + 1);
    CHECK(countInBox(1, 0, 5, 0, 9, -B, B) == 2 * B + 1);
    CHECK(countInBox(B, B - 1, 1, -B, B, -B, B) == 2);
    // The largest number not payable with coprime coins a, b is ab - a - b.
    for (ll a = 1; a <= 30; a++) for (ll b = 1; b <= 30; b++) if (gcdOf(a, b) == 1) {
        ll worst = -1;
        for (ll c = 0; c <= a * b; c++) if (countInBox(a, b, c, 0, c, 0, c) == 0) worst = c;
        CHECK(worst == a * b - a - b);
    }
}
