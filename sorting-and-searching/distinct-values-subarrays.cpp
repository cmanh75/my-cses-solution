//problem "test"
//created in 10:34:28 - Thu 04/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;

int n, a[N];
map < int, int > d;

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    long long ans = 0;
    int l = 0;
    for (int i = 1; i <= n; i++) {
        l = max(l, d[a[i]]);
        d[a[i]] = i;
        ans += i - l;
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
