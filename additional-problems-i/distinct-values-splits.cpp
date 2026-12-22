//problem "test"
//created in 18:12:57 - Sun 02/11/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
const int mod = 1e9 + 7;

int d[N], a[N], n, it[N * 4], dp[N];
map < int, int > last;

int get(int i, int l, int r, int le, int ri) {
    if (l > ri || r < le) {
        return 0;
    }
    if (l >= le && r <= ri) {
        return it[i];
    }
    int mid = (l + r) / 2;
    return (get(i * 2, l, mid, le, ri) + get(i * 2 + 1, mid + 1, r, le, ri)) % mod;
}

void update(int i, int l, int r, int pos, int val) {
    if (l == r) {
        it[i] = val;
        return;
    }
    int mid = (l + r) / 2;
    if (mid >= pos) {
        update(i * 2, l, mid, pos, val);
    }
    else {
        update(i * 2 + 1, mid + 1, r, pos, val);
    }
    it[i] = (it[i * 2] + it[i * 2 + 1]) % mod;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    long long ans = 0, s = 0;
    int mx = 0;
    update(1, 0, n, 0, 1);
    for (int i = 1; i <= n; i++) {
        mx = max(mx, last[a[i]]);
        dp[i] = get(1, 0, n, mx, i - 1);
        update(1, 0, n, i, dp[i]);
        last[a[i]] = i;
    }
    cout << dp[n];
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
