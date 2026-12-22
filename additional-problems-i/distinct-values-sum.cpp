//problem "test"
//created in 18:12:57 - Sun 02/11/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;

int d[N], a[N], n;
map < int, int > last;

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    long long ans = 0, s = 0;
    for (int i = 1; i <= n; i++) {
        s += i - last[a[i]];
        last[a[i]] = i;
        ans += s;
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
