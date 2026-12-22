// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
#include <ios>
using namespace std;

const int N = 2e5 + 5;

int n, m, p, d[N], h[N], s[N], f[N], x;
long long dp[N], pre[N], t[N];

struct Line {
    int x;
    long long y;

    long long get(int z) {
        return 1ll * z * x + y;
    }
};

struct Node {
    Line line;
    Node *left, *right;

    Node(Line _line) {
        line = _line;
    }
};

struct Li_chao {
    Node *rt = nullptr;

    void add(Line z) {
        add(rt, 0, 1000000, z);
    }

    void add(Node *&rt, int l, int r, Line z) {
        if (rt == nullptr) {
            rt = new Node(z);
            return;
        }
        int mid = (l + r) / 2;
        bool left_better = (z.get(l) < rt->line.get(l));
        bool mid_better = (z.get(mid) < rt->line.get(mid));
        if (mid_better) {
            swap(rt->line, z);
        }
        if (l == r) {
            return;
        }
        if (left_better == mid_better) {
            add(rt->right, mid + 1, r, z);
        }
        else {
            add(rt->left, l, mid, z);
        }
    }

    long long get(int p) {
        return get(rt, 0, 1000000, p);
    }

    long long get(Node *rt, int l, int r, int p) {
        if (rt == nullptr) {
            return 1e18;
        }
        if (l > p || r < p) {
            return 1e18;
        }
        int mid = (l + r) / 2;
        return min({rt->line.get(p), get(rt->left, l, mid, p), get(rt->right, mid + 1, r, p)});
    }
};

int main() {
	cin >> n >> x;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> f[i];
    }
    Li_chao w;
    w.add({x, 0});
    long long ans = 1e18;
    for (int i = 1; i <= n; i++) {
        dp[i] = w.get(s[i]);
        ans = min(ans, dp[i]);
        w.add({f[i], dp[i]});
    }
    cout << dp[n];
}
