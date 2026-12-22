//problem "test"
//created in 10:34:28 - Thu 04/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
const int mod = 1e9 + 7;

int n, a[N], dp[N], f[N];
map < int, int > d;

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

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    f[0] = 1;
    long long ans = 0, z = 1;
    for (int i = 1; i <= n; i++) {
        ans = (ans + 1ll * z * power((d[a[i]] + 1), mod - 2) % mod) % mod;
        z = 1ll * z * power((d[a[i]] + 1), mod - 2) % mod;
        d[a[i]]++;
        z = 1ll * z * (d[a[i]] + 1) % mod;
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
