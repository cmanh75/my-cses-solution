//problem "test"
//created in 09:22:06 - Wed 10/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int n, m;

struct Node {
    Node *l, *r;
    int sz, w, val;
    long long sum;
    bool rev;
    Node(int v): val(v), sum(v), l(NULL), r(NULL), sz(1), w(rand()), rev(0){};
} *rt;

void update(Node *&t) {
    t->sz = (t->l ? t->l->sz : 0) + (t->r ? t->r->sz : 0) + 1;
    t->sum = (t->l ? t->l->sum : 0) + (t->r ? t->r->sum : 0) + t->val;
}

int cnt(Node *t) {
    return (t ? t->sz : 0);
}

void push(Node *t) {
    if (t == NULL) {
        return;
    }
    if (t->rev) {
        t->rev = 0;
        swap(t->l, t->r);
        if (t->l) {
            t->l->rev ^= 1;
        }
        if (t->r) {
            t->r->rev ^= 1;
        }
    }
}

void merge(Node *&t, Node *l, Node *r) {
    push(l);
    push(r);
    if (!l || !r) {
        t = (l ? l : r);
        return;
    }
    if (l->w > r->w) {
        merge(l->r, l->r, r);
        t = l;
    }
    else {
        merge(r->l, l, r->l);
        t = r;
    }
    update(t);
}

void split(Node *t, Node *&l, Node *&r, int val) {
    push(t);
    if (t == NULL) {
        l = r = NULL;
        return;
    }
    if (cnt(t->l) >= val) {
        split(t->l, l, t->l, val);
        r = t;
    }
    else {
        split(t->r, t->r, r, val - cnt(t->l) - 1);
        l = t;
    }
    update(t);
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int c;
        cin >> c;
        merge(rt, rt, new Node(c));
    }
    for (int i = 1; i <= m; i++) {
        int x, y, t;
        cin >> t >> x >> y;
        Node *a, *b, *c;
        split(rt, a, b, x - 1);
        split(b, b, c, y - x + 1);
        // out(a);
        // cout << "\n";
        // out(b);
        // cout << "\n";
        // out(c);
        // cout << "\n";
        if (t == 1) {
            b->rev ^= 1;
        }
        else {
            cout << b->sum << "\n";
        }
        merge(rt, a, b);
        merge(rt, rt, c);
        // out(rt);
        // cout << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    #define task "test"
    if(fopen(task ".inp", "r")) {
        freopen(task ".inp", "r", stdin);
        freopen(task ".out", "w", stdout);
    }
    int test = 1;
    while (test--) {
        solve();
    }
}
