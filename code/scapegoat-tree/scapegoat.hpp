#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sorted multiset. Erased keys stay in the tree as dead nodes until a rebuild.
struct Scapegoat {
    struct Node { long long key; int left, right, nodes, alive; bool dead; };
    vector<Node> a{{0, 0, 0, 0, 0, false}};
    vector<int> freeList, order;
    int root = 0;

    void pull(int t) {
        const Node &l = a[a[t].left], &r = a[a[t].right];
        a[t].nodes = l.nodes + 1 + r.nodes;
        a[t].alive = l.alive + !a[t].dead + r.alive;
    }
    bool tooHeavy(int t) const {  // a child holds more than 7/10 of the nodes below t
        return 10LL * max(a[a[t].left].nodes, a[a[t].right].nodes) > 7LL * a[t].nodes;
    }
    void collect(int t) {  // live nodes in sorted order; dead ones are recycled
        if (t == 0) return;
        collect(a[t].left);
        (a[t].dead ? freeList : order).push_back(t);
        collect(a[t].right);
    }
    int build(int from, int to) {  // perfectly balanced tree from order[from, to)
        if (from == to) return 0;
        int mid = (from + to) / 2, t = order[mid];
        a[t].left = build(from, mid);
        a[t].right = build(mid + 1, to);
        pull(t);
        return t;
    }
    int rebuild(int t) {
        order.clear();
        collect(t);
        return build(0, order.size());
    }
    void insert(long long x) {
        int id;
        if (freeList.empty()) { id = a.size(); a.push_back({}); }
        else { id = freeList.back(); freeList.pop_back(); }
        a[id] = {x, 0, 0, 1, 1, false};
        int* link = &root;           // the variable that must point to the new node
        while (*link) {
            Node& v = a[*link];
            v.nodes++;
            v.alive++;
            link = x < v.key ? &v.left : &v.right;
        }
        *link = id;
        link = &root;                // second walk: look for the highest heavy node
        while (*link != id && !tooHeavy(*link)) {
            Node& v = a[*link];
            link = x < v.key ? &v.left : &v.right;
        }
        if (*link != id) *link = rebuild(*link);
    }
    int countLess(long long x) const {
        int t = root, answer = 0;
        while (t) {
            const Node& v = a[t];
            if (v.key < x) { answer += a[v.left].alive + !v.dead; t = v.right; }
            else t = v.left;
        }
        return answer;
    }
    int nodeAt(int k) const {  // the live node of 0-based rank k, 0 <= k < size()
        int t = root;
        while (true) {
            int before = a[a[t].left].alive;
            if (k < before) t = a[t].left;
            else if (k == before && !a[t].dead) return t;
            else { k -= before + !a[t].dead; t = a[t].right; }
        }
    }
    long long kth(int k) const { return a[nodeAt(k)].key; }
    int size() const { return a[root].alive; }

    bool erase(long long x) {  // one copy; false if x is absent
        int k = countLess(x);
        if (k == size() || kth(k) != x) return false;
        int t = root;
        while (true) {  // same walk as nodeAt, lowering the live counts on the way
            a[t].alive--;
            int before = a[a[t].left].alive;
            if (k < before) t = a[t].left;
            else if (k == before && !a[t].dead) break;
            else { k -= before + !a[t].dead; t = a[t].right; }
        }
        a[t].dead = true;
        if (2 * a[root].alive < a[root].nodes) root = rebuild(root);
        return true;
    }
};
