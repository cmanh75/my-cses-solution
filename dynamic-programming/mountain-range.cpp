//problem "test"
//created in 16:19:17 - Thu 28/08/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;

int n, a[N], dp[N];
pair < int, int > f[N][20];

int get(int l, int r) {
    int o = log2(r - l + 1);
    return max(f[l][o], f[r - (1 << o) + 1][o]).second;
}

int cal(int l, int r, int i) {
    if (l > r) {
        return 0;
    }
    int z = get(l, r);
    dp[i] = max(cal(l, z - 1, z), cal(z + 1, r, z)) + (a[i] > a[z]);
    return dp[i];
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    } 
    for (int i = 1; i <= n; i++) {
        f[i][0] = make_pair(a[i], i);
    }
    for (int i = 1; i <= log2(n); i++) {
        for (int j = 1; j <= n - (1 << i) + 1; j++) {
            f[j][i] = max(f[j][i - 1],f[j + (1 << (i - 1))][i - 1]);
        }
    }
    // cout << get(2, 4);
    cout << cal(1, n, get(1, n)) + 1;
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
