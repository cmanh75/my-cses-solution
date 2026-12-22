#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int d[N], m, n, ans = 1e9;
vector < int > a[N];

void bfs(int x) {
    for (int i = 1; i <= n; i++) {
        d[i] = 0;
    }
    queue < pair < int, int > > qu;
    qu.push(make_pair(x, 0));
    while (qu.size()) {
        pair < int, int > z = qu.front();
        qu.pop();
        for (int j : a[z.first]) {
            if (j == z.second) {
                continue;
            }
            if (d[j] == 0) {
                d[j] = d[z.first] + 1;
                qu.push(make_pair(j, z.first));
            }
            else {
                ans = min(ans, d[j] + d[z.first] + 1);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
//    freopen("test.inp", "r", stdin);
//    freopen("test.out", "w", stdout);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int x, y;
        cin >> x >> y;
        a[x].push_back(y);
        a[y].push_back(x);
    }
    for (int i = 1; i <= n; i++) {
        bfs(i);
    }
    if (ans == 1e9) {
        cout << -1;
        return 0;
    }
    cout << ans;
}
