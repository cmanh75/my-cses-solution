//problem "test1"
//created in 11:05:09 - Mon 08/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 505;

vector < int > a[N];
int n, m, t[N], vis[N], c[N][N], f[N][N];

bool bfs() {
    queue < int > qu;
    qu.push(1);
    for (int i = 1; i <= n; i++) {
        t[i] = -1;
    }
    t[1] = 0;
    while (qu.size()) {
        int x = qu.front();
        qu.pop();
        if (x == n) {
            return true;
        }
        for (int j : a[x]) {
            if (t[j] == -1 && c[x][j] > f[x][j]) {
                t[j] = x;
                qu.push(j);
            }
        }
    }
    return false;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int x, y, z;
        cin >> x >> y;
        c[x][y]++;
        c[y][x]++;
        a[x].push_back(y);
        a[y].push_back(x);
    }
    while (bfs()) {
        int add_flow = 1e9;
        for (int v = n; v != 1; v = t[v]) {
            int u = t[v];
            add_flow = min(add_flow, c[u][v] - f[u][v]);
        }
        for (int v = n; v != 1; v = t[v]) {
            int u = t[v];
            f[u][v] += add_flow;
            f[v][u] -= add_flow;
        }
    }
    queue < int > qu;
    qu.push(1);
    vis[1] = 1;
    while (qu.size()) {
        int x = qu.front();
        qu.pop();
        for (int j : a[x]) {
            if (!vis[j] && c[x][j] > f[x][j]) {
                qu.push(j);
                vis[j] = 1;
            }
        }
    }
    vector < pair < int, int > > ans;
    for (int i = 1; i <= n; i++) {
        if (vis[i]) {
            for (int j = 1; j <= n; j++) {
                if (c[i][j] > 0 && vis[j] == 0) {
                    ans.push_back(make_pair(i, j));
                }
            }
        }
    }
    cout << ans.size() << "\n";
    for (pair < int, int > j : ans) {
        cout << j.first << " " << j.second << "\n";
    }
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
