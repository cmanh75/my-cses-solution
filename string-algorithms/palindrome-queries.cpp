#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;
const int mod = 1e9 + 7;

int n, pos[N], p[N], m;
string s;

struct Node {
    int hsh, rev_hsh;
} it[N * 4];

void build(int i, int l, int r) {
    if (l == r) {
        it[i].hsh = s[l] - 'a' + 1;
        it[i].rev_hsh = s[l] - 'a' + 1;
        return;
    }
    int mid = (l + r) / 2;
    build(i * 2, l, mid);
    build(i * 2 + 1, mid + 1, r);
    it[i].hsh = (1ll * it[i * 2].hsh * p[r - mid] % mod + it[i * 2 + 1].hsh) % mod;
    it[i].rev_hsh = (1ll * it[i * 2 + 1].rev_hsh * p[mid - l + 1] % mod + it[i * 2].rev_hsh) % mod;
}

void update(int i, int l, int r, int pos, int v) {
    if (l > pos || r < pos) {
        return;
    }
    if (l == r) {
        it[i].hsh = it[i].rev_hsh = v;
        return;
    }
    int mid = (l + r) / 2;
    update(i * 2, l, mid, pos, v);
    update(i * 2 + 1, mid + 1, r, pos, v);
    it[i].hsh = (1ll * it[i * 2].hsh * p[r - mid] % mod + it[i * 2 + 1].hsh) % mod;
    it[i].rev_hsh = (1ll * it[i * 2 + 1].rev_hsh * p[mid - l + 1] % mod + it[i * 2].rev_hsh) % mod;
}

pair < int, int > get(int i, int l, int r, int le, int ri, int type) {
    if (l > ri || r < le) {
        return {0, 0};
    }
    if (l >= le && r <= ri) {
        return {(type == 0 ? it[i].hsh : it[i].rev_hsh), r - l + 1};
    }
    int mid = (l + r) / 2;
    int ans;
    pair < int, int > x = get(i * 2, l, mid, le, ri, type);
    pair < int, int > y = get(i * 2 + 1, mid + 1, r, le, ri, type);
    if (type == 0) {
        return {(1ll * x.first * p[y.second] % mod + y.first) % mod, x.second + y.second};
    }
    else {
        return {(1ll * y.first * p[x.second] % mod + x.first) % mod, x.second + y.second};
    }
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    #define task "test"
    if(fopen(task ".inp", "r")) {
        freopen(task ".inp", "r", stdin);
        freopen(task ".out", "w", stdout);
    }
    cin >> n >> m >> s;
    p[0] = 1;
    for (int i = 1; i <= n; i++) {
        p[i] = 1ll * p[i - 1] * 31 % mod;
    }
    build(1, 0, n - 1);
    for (int i = 1; i <= m; i++) {
        int c, x;
        cin >> c >> x;
        if (c == 1) {
            char y;
            cin >> y;
            update(1, 0, n - 1, x - 1, y - 'a' + 1);
        }
        else {
            int y;
            cin >> y;
            cout << (get(1, 0, n - 1, x - 1, y - 1, 0).first == get(1, 0, n - 1, x - 1, y - 1, 1).first ? "YES" : "NO") << "\n";
        }
    }
}
