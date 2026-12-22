//problem "test"
//created in 08:51:52 - Wed 12/11/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 3e3 + 5;

int n, m, a[N];
long long s[N], f[N], w[N][N], dp[N], pre[N];

void cal(int l, int r, int le, int ri) {
    if (l > r) {
        return;
    }
    int mid = (l + r) / 2;
    int z = min(mid - 1, ri);
    int opt = l;
    for (int j = le; j <= z; j++) {
        if (dp[mid] > pre[j] + w[j + 1][mid]) {
            opt = j;
            dp[mid] = pre[j] + w[j + 1][mid];
        }
    }
    cal(l, mid - 1, le, opt);
    cal(mid + 1, r, opt, ri);
}

long long cost(int i, int k, int j) {
    return 1ll * k * (s[k] - s[i - 1]) - (f[k] - f[i - 1]) + (f[j] - f[k - 1]) - 1ll * k * (s[j] - s[k - 1]);
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
        f[i] = f[i - 1] + 1ll * a[i] * i;
    }
    for (int i = 1; i <= n; i++) {
        int k = i;
        for (int j = i + 1; j <= n; j++) {
            w[i][j] = cost(i, k, j);
            while (s[k] - s[i - 1] < s[j] - s[k]) {
                k++;
                w[i][j] = min(w[i][j], cost(i, k, j)); 
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        pre[i] = w[1][i];
        dp[i] = 1e18;
    }
    for (int i = 2; i <= m; i++) {
        cal(1, n, 1, n);
        for (int j = 1; j <= n; j++) {
            pre[j] = dp[j];
            dp[j] = 1e18;
        }
    }
    cout << pre[n];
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
