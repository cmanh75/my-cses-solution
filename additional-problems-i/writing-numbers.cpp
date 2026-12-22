//problem "test"
//created in 14:01:18 - Wed 03/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

long long n, f[N];

bool check(long long x) {
    long long ans = 0;
    int i = 0;
    long long y = x;
    while (x) {
        int z = x % 10;
        x /= 10;
        ans += f[i] * x + (z > 1 ? f[i] : (z == 1 ? y % f[i] + 1 : 0)); 
        i++;
    }
    return ans <= n;
}

void solve() {
    cin >> n;
    long long l = 1, r = 1e19, ans;
    while (l <= r) {
        long long mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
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
    f[0] = 1;
    for (int i = 1; i <= 18; i++) {
        f[i] = f[i - 1] * 10;
    }
    while (test--) {
        solve();
    }
}
