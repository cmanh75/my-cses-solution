//problem "test1"
//created in 08:49:46 - Mon 08/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 505;

const int mod = 1e9 + 7;

int dp[N][N], f[N], g[N];

int power(int x, int y) {
    if (y == 0) {
        return 1;
    }
    int t = power(x, y / 2);
    if (y & 1) {
        return 1ll * t * t % mod * x % mod;
    }
    return 1ll * t * t % mod;
}

int c(int x, int y) {
    return 1ll * g[y] * f[x] % mod * f[y - x] % mod;
}

void solve() {
    string s;
    cin >> s;
    int n = s.size();
    s = " " + s;
    g[0] = 1;
    for (int i = 1; i <= n; i++) {
        g[i] = 1ll * g[i - 1] * i % mod;
    }
    for (int i = 0; i <= n; i++) {
        dp[i + 1][i] = 1;
    }
    f[n] = power(g[n], mod - 2);
    for (int i = n - 1; i >= 0; i--) {
        f[i] = 1ll * f[i + 1] * (i + 1) % mod;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = i - 1; j > 0; j -= 2) {
            for (int k = j + 1; k <= i; k += 2) {
                if (s[j] == s[k]) {
                    dp[j][i] = (dp[j][i] + 1ll * dp[j + 1][k - 1] * dp[k + 1][i] % mod * c((k - j + 1) / 2, (i - j + 1) / 2)) % mod;
                }
            }
        }
    }
    cout << dp[1][n];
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
