#include "stacks-queues-deques/growing_array.hpp"
#include "stacks-queues-deques/brackets.hpp"
#include "stacks-queues-deques/ring_deque.hpp"
#include "stacks-queues-deques/fold_queue.hpp"
#include "stacks-queues-deques/fold_deque.hpp"
#include "stacks-queues-deques/linked_list.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// Affine maps x -> a x + b (mod M): associative but not commutative.
typedef long long ll;
const ll M = 998244353;
typedef pair<ll, ll> Aff;
Aff compose(Aff f, Aff g) { return {f.first * g.first % M, (g.first * f.second + g.second) % M}; }

// Repeatedly delete an adjacent matching pair.
bool balancedBrute(string s) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (string p : {"()", "[]", "{}"}) {
            size_t i = s.find(p);
            if (i != string::npos) { s.erase(i, 2); changed = true; }
        }
    }
    return s.empty();
}

int main() {
    mt19937 rng(5);
    auto rnd = [&](int n) { return (int)(rng() % n); };
    for (int it = 0; it < 3000; it++) {
        GrowingArray<string> a;
        vector<string> b;
        for (int q = 0; q < 60; q++) {
            if (rnd(3) || b.empty()) {
                if (!b.empty() && rnd(4) == 0) { a.push(a[0]); b.push_back(string(b[0])); }
                else { string s = to_string(rng()); a.push(s); b.push_back(s); }
            } else { a.pop(); b.pop_back(); }
            CHECK(a.size == (int)b.size() && a.size <= a.capacity);
            for (int i = 0; i < a.size; i++) CHECK(a[i] == b[i]);
        }
    }
    CHECK(matchBrackets("").empty());
    int good = 0;
    for (int it = 0; it < 100000; it++) {
        int n = 1 + rnd(8);
        string s;
        for (int i = 0; i < n; i++) s += "()[]{}"[rnd(it % 2 ? 2 : 6)];
        auto p = matchBrackets(s);
        bool ok = balancedBrute(s);
        good += ok;
        CHECK(ok == !p.empty());
        if (ok) for (int i = 0; i < n; i++) {
            CHECK(p[p[i]] == i && p[i] != i);
            CHECK(balancedBrute(s.substr(min(i, p[i]), abs(i - p[i]) + 1)));
            // the inside must be balanced too, or i was matched with a wrong partner
            CHECK(balancedBrute(s.substr(min(i, p[i]) + 1, abs(i - p[i]) - 1)));
        }
    }
    CHECK(good > 1000);
    for (int it = 0; it < 5000; it++) {
        int cap = 1 + rnd(9);
        RingDeque<int> d(cap);
        FoldQueue<Aff, Aff (*)(Aff, Aff)> fq(compose);
        FoldDeque<Aff, Aff (*)(Aff, Aff)> fd(compose);
        deque<int> e;
        deque<Aff> eq, ed;
        auto fold = [](const deque<Aff>& v) {
            Aff r = v[0];
            for (size_t i = 1; i < v.size(); i++) r = compose(r, v[i]);
            return r;
        };
        for (int q = 0; q < 60; q++) {
            int t = rnd(4), x = rng();
            if (t < 2 && (int)e.size() < cap) {
                if (t) { d.pushBack(x); e.push_back(x); } else { d.pushFront(x); e.push_front(x); }
            } else if (!e.empty()) {
                if (t % 2) { CHECK(d.popBack() == e.back()); e.pop_back(); }
                else { CHECK(d.popFront() == e.front()); e.pop_front(); }
            }
            CHECK(d.count == (int)e.size());
            for (int i = 0; i < d.count; i++) CHECK(d[i] == e[i]);

            Aff f = {rnd(5), rnd(1000)};
            if (rnd(2) || eq.empty()) { fq.push(f); eq.push_back(f); } else { fq.pop(); eq.pop_front(); }
            CHECK(fq.size() == (int)eq.size());
            if (!eq.empty()) CHECK(fq.fold() == fold(eq));

            t = rnd(4);
            if (t == 0 || ed.empty()) { fd.pushBack(f); ed.push_back(f); }
            else if (t == 1) { fd.pushFront(f); ed.push_front(f); }
            else if (t == 2) { fd.popBack(); ed.pop_back(); }
            else { fd.popFront(); ed.pop_front(); }
            CHECK(fd.size() == (int)ed.size());
            if (!ed.empty()) CHECK(fd.fold() == fold(ed));
        }
        int n = rnd(9);
        LinkedList L(n);
        vector<int> v;
        vector<pair<int, vector<int>>> undo;
        CHECK(L.next[0] == 0 && L.prev[0] == 0);
        auto same = [&] {
            vector<int> x, y;
            for (int i = L.next[0]; i; i = L.next[i]) x.push_back(i);
            for (int i = L.prev[0]; i; i = L.prev[i]) y.push_back(i);
            reverse(y.begin(), y.end());
            return x == v && y == v;
        };
        for (int q = 0; q < 20 && n; q++) {
            int id = 1 + rnd(n);
            auto p = find(v.begin(), v.end(), id);
            if (p == v.end()) {
                int at = rnd(v.size() + 1);
                L.insertAfter(at ? v[at - 1] : 0, id);
                v.insert(v.begin() + at, id);
            } else { L.erase(id); v.erase(p); }
            CHECK(same());
        }
        while (!v.empty()) {
            int at = rnd(v.size());
            undo.push_back({v[at], v});
            L.erase(v[at]); v.erase(v.begin() + at);
            CHECK(same());
        }
        while (!undo.empty()) { L.restore(undo.back().first); v = undo.back().second; undo.pop_back(); CHECK(same()); }
    }
    const int N = 1000000;
    GrowingArray<int> g;
    RingDeque<int> rd(N);
    auto mn = [](int a, int b) { return min(a, b); };
    FoldQueue<int, decltype(mn)> q(mn);
    FoldDeque<int, decltype(mn)> dq(mn);
    LinkedList L(N);
    for (int i = 0; i < N; i++) {
        g.push(i); rd.pushFront(i); q.push(i); dq.pushBack(i); L.insertAfter(i, i + 1);
    }
    CHECK(g.size == N && rd[0] == N - 1);
    for (int i = 0; i < N; i++) {
        CHECK(q.fold() == i); q.pop();
        CHECK(dq.fold() == i / 2 + i % 2);
        if (i % 2) dq.popBack(); else dq.popFront();
        L.erase(i + 1);
    }
    CHECK(L.next[0] == 0);
    string s(N, '('); s += string(N, ')');
    CHECK(matchBrackets(s)[0] == 2 * N - 1);
}
