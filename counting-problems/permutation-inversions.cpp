//problem "test1"
//created in 10:52:01 - Mon 08/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 130005;

const int mod = 1e9 + 7;

int dp[505][N], f[505][N];

void solve() {
    int n, k;
    cin >> n >> k;
    int z = min(k, n * (n - 1) / 4);
    for (int i = 1; i <= n; i++) {
        f[i][0] = 1;
        dp[i][0] = 1;
        for (int j = 1; j <= z; j++) {
            dp[i][j] = (f[i - 1][j] - (j >= i ? f[i - 1][j - i] : 0) + mod) % mod;
            f[i][j] = (f[i][j - 1] + dp[i][j]) % mod;
        }
    }
    if (k > z) {
        cout << dp[n][n * (n - 1) / 2 - k];
        return;
    }
    cout << dp[n][k];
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
