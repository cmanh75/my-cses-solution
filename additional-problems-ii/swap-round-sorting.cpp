//problem "test"
//created in 11:27:59 - Wed 03/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;

int n, a[N], d[N];
vector < int > res;
vector < pair < int, int > > ans;

bool check0() {
    for (int i = 1; i <= n; i++) {
        if (a[i] != i) {
            return false;
        }
    }
    cout << 0 << "\n";
    return true;
}

bool check1() {
    for (int i = 1; i <= n; i++) {
        if (a[a[i]] != i) {
            return false;
        }
        if (a[i] < i) {
            ans.push_back(make_pair(a[i], i));
        }
    }
    return true;
}

void dfs(int i) {
    d[i] = 1;
    res.push_back(i);
    if (d[a[i]]) {
        return;
    }
    dfs(a[i]);
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    if (check0()) {
        return;
    }
    if (check1()) {
        cout << 1 << "\n";
        cout << ans.size() << "\n";
        for (auto z : ans) {
            cout << z.first << " " << z.second << "\n";
        }
        return;
    }
    for (int i = 1; i <= n; i++) {
        res.clear();
        if (!d[i]) {
            dfs(i);
        }
        int k = res.size();
        for (int i = 0; i < k / 2; i++) {
            ans.push_back(make_pair(res[i], res[k - 1 - i]));
        }
    }
    cout << 2 << "\n";
    cout << ans.size() << "\n";
    for (auto z : ans) {
        cout << z.first << " " << z.second << "\n";
        swap(a[z.first], a[z.second]);
    }
    ans.clear();
    check1();
    cout << ans.size() << "\n";
    for (auto z : ans) {
        cout << z.first << " " << z.second << "\n";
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
