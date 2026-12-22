//problem "test"
//created in 18:28:47 - Sun 24/08/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 4e5 + 5;

int n, m, a[N], f[N][30];
long long s[N], k;

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        a[i + n] = a[i];
    }
    for (int i = 1; i <= n * 2; i++) {
        s[i] = s[i - 1] + a[i];
    }
    for (int i = 1; i <= 2 * n; i++) {
        int u = upper_bound(s + 1, s + 2 * n + 1, s[i] + k) - s - 1;
        f[i][0] = u;
    }
    for (int i = 1; i <= log2(n); i++) {
        for (int j = 1; j <= n * 2; j++) {
            f[j][i] = f[f[j][i - 1]][i - 1];
        }
    }
    int res = 1e9;
    for (int j = 1; j <= n; j++) {
        int x = j, ans = 0;
        for (int i = log2(n); i >= 0; i--) {
            if (f[x][i] < j + n) {
                ans += (1 << i);
                x = f[x][i];
            }
        }
        res = min(res, ans + 1);
    }
    cout << res;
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
