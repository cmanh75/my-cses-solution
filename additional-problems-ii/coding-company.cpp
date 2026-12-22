//problem "test"
//created in 09:36:58 - Mon 25/08/2025
#include<bits/stdc++.h>
using namespace std;
 
const int N = 105;
const int mod = 1e9 + 7;
 
int n, m, a[N], dp[N][N][5005];
 
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    sort(a + 1, a + n + 1);
    dp[0][0][0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            for (int k = 0; k <= m; k++) {
                if (k - j * (a[i] - a[i - 1]) >= 0) {
                    dp[i][j][k] = (dp[i][j][k] + 1ll * dp[i - 1][j][k - j * (a[i] - a[i - 1])] * (j + 1) % mod) % mod;
                }
                if (k - (j + 1) * (a[i] - a[i - 1]) >= 0) {
                    dp[i][j][k] = (dp[i][j][k] + 1ll * dp[i - 1][j + 1][k - (j + 1) * (a[i] - a[i - 1])] * (j + 1) % mod) % mod;
                }
                if (j > 0 && k - (j - 1) * (a[i] - a[i - 1]) >= 0) {
                    dp[i][j][k] = (dp[i][j][k] + dp[i - 1][j - 1][k - (j - 1) * (a[i] - a[i - 1])]) % mod;
                }
            }
        }
    }
    int ans = 0;
    for (int i = 0; i <= m; i++) {
        ans = (ans + dp[n][0][i]) % mod;
    }
    cout << ans;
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
