//problem "test1"
//created in 11:05:09 - Mon 08/09/2025
#include<bits/stdc++.h>
using namespace std;
 
const int N = 1005;
 
vector < int > a[N], ans;
int n, m, t[N], c[N][N], f[N][N], vis[N];
vector < pair < int, int > > b[N];
 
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

void dfs(int i) {
    ans.push_back(i);
    if (i == n) {
        return;
    }
    for (pair < int, int > j : b[i]) {
        if (f[i][j.first] > 0 && !vis[j.second]) {
            vis[j.second] = 1;
            dfs(j.first);
            return;
        }
    }
}
 
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int x, y, z;
        cin >> x >> y;
        c[x][y]++;
        a[x].push_back(y);
        a[y].push_back(x);
        b[x].push_back(make_pair(y, i));
    }
    int res = 0;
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
        res++;
    }
    cout << res << "\n";
    for (int i = 0; i < res; i++) {
        ans.clear();
        dfs(1);
        cout << ans.size() << "\n";
        for (int j : ans) {
            cout << j << " ";
        }
        cout << "\n";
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
