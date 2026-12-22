//problem "test"
//created in 10:58:49 - Fri 05/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 1e3 + 5;
int d[N][N];
int dx[] = {1, 1, -1, -1, 2, 2, -2, -2};
int dy[] = {-2, 2, -2, 2, -1, 1, -1, 1};

void solve() {
    int n;
    cin >> n;
    queue < pair < int, int > > qu;
    d[1][1] = 1;
    qu.push(make_pair(1, 1));
    while (qu.size()) {
        pair < int, int > z = qu.front();
        int x = z.first;
        int y = z.second;
        qu.pop();
        for (int i = 0; i < 8; i++) {
            int u = x + dx[i]; 
            int v = y + dy[i]; 
            if (u > 0 && v > 0 && u <= n && v <= n && !d[u][v]) {
                qu.push(make_pair(u,v));
                d[u][v] = d[x][y] + 1;
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << d[i][j] - 1 << " ";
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
