//problem "test"
//created in 17:39:45 - Wed 10/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 505;

bool d[N];
int k = 0;
map < vector < int > , int > f;

void solve() {
    string s;
    cin >> s;
    vector < char > c;
    for (int i = 0; i < s.size(); i++) {
        if (!d[s[i]]) {
            d[s[i]] = 1;
            c.push_back(s[i]);
        }
    }
    sort(c.begin(), c.end());
    long long ans = 0;
    vector < int > g(c.size(), 0);
    f[g] = 1;
    for (int i = 0; i < s.size(); i++) {
        int z = lower_bound(c.begin(), c.end(), s[i]) - c.begin();
        g[z]++;
        vector < int > temp;
        bool ok = true;
        for (int j : g) {
            if (j == 0) {
                ok = false;
                break;
            }
            temp.push_back(j - 1);
        }
        if (ok) {
            g = temp;
        }
        // for (int j : g) {
        //     cout << j << " ";
        // }
        // cout << "\n";
        ans += f[g];
        f[g]++;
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
