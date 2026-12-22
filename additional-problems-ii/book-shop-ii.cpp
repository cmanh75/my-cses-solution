//problem "test"
//created in 17:53:47 - Sun 24/08/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int n, m, h[N], s[N], k[N];
long long dp[105][N];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> h[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> k[i];
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < h[i]; j++) {
            deque < int > dq;
            for (int l = j; l <= m; l += h[i]) {
                if (dq.size() && (l - dq.front()) / h[i] > k[i]) {
                    dq.pop_front();
                }
                while (dq.size() && dp[i - 1][dq.back()] - 1ll * dq.back() / h[i] * s[i] <= dp[i - 1][l] - 1ll * l / h[i] * s[i]) {
                    dq.pop_back();
                }
                dq.push_back(l);
                dp[i][l] = dp[i - 1][dq.front()] + 1ll * (l - dq.front()) / h[i] * s[i];
            }
        }
    }
    long long ans = -1e18;
    for (int i = 1; i <= m; i++) {
        ans = max(ans, dp[n][i]);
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
