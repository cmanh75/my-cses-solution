//problem "test"
//created in 09:14:33 - Wed 03/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 105;

int n, c[N][N], d[N], f[N][N], row, col;
char res[N][N];
vector < int > a[N];

bool bfs(int x) {
    queue < int > qu;
    qu.push(x);
    for (int i = 1; i <= n * 2 + 1; i++) {
        d[i] = -1;
    } 
    while (qu.size()) {
        int x = qu.front();
        qu.pop();
        for (int j : a[x]) {
            if (d[j] < 0 && f[x][j] < c[x][j]) {
                d[j] = x;
                qu.push(j);
            }
        }
    }
    return d[n * 2 + 1] >= 0;
}

int increase(int x, int z) {
    if (x == 2 * n + 1) {
        return z;
    }
    for (int j : a[x]) {
        if (d[j] == x) {
            int mi = increase(j, min(z, c[x][j] - f[x][j]));
            if (mi != 0) {
                f[x][j] += mi;
                f[j][x] -= mi;
                return mi;
            }
        }
    }
    return 0;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        a[0].push_back(i);
        a[i].push_back(0);
        c[0][i] = x;
        row += x;
    }
    for (int i = n + 1; i <= n * 2; i++) {
        int x;
        cin >> x;
        a[n * 2 + 1].push_back(i);
        a[i].push_back(n * 2 + 1);
        c[i][n * 2 + 1] = x;
        col += x;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = n + 1; j <= 2 * n; j++) {
            a[i].push_back(j);
            a[j].push_back(i);
            c[i][j] = 1;
        }
    }
    int ans = 0;
    while (bfs(0)) {
        ans += increase(0, 1e9);
    }
    if (ans != row || row != col) {
        cout << -1;
        return;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = n + 1; j <= n * 2; j++) {
            res[i][j - n] = (f[i][j] ? 'X' : '.');
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << res[i][j];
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
