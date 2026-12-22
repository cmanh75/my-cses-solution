//problem "test"
//created in 11:19:09 - Thu 04/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int n, m;

struct Node {
    char val;
    int w, sz;
    Node *l, *r;
    Node(char c) : val(c), w(rand()), sz(1), l(NULL), r(NULL) {}
} *root;

int cnt(Node *t) {
    return (!t ? 0 : t->sz);
}

void merge(Node *&t, Node *l, Node *r) {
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
    t->sz = (t->l ? t->l->sz : 0) + (t->r ? t->r->sz : 0) + 1;
}

void split(Node *t, Node *&l, Node *&r, int val) {
    if (!t) {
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
    t->sz = (t->l ? t->l->sz : 0) + (t->r ? t->r->sz : 0) + 1;
}

void out(Node *t) {
    if (t == NULL) {
        return;
    }
    out(t->l);
    cout << t->val;
    out(t->r);
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        char c;
        cin >> c;
        merge(root, root, new Node(c));
    }
    for (int i = 1; i <= m; i++) {
        int x, y;
        Node *a, *b, *c, *d;
        cin >> x >> y;
        split(root, a, b, x - 1);
        split(b, b, c, y - x + 1);
        // out(a);
        // cout << "\n";
        // out(b);
        // cout << "\n";
        // out(c);
        // cout << "\n";
        merge(root, a, c);
        merge(root, root, b);
    }
    out(root);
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
