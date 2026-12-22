//problem "test"
//created in 11:12:22 - Fri 05/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int d[30];

void solve() {
    string s;
    cin >> s;
    for (int i = 0; i < s.size(); i++) {
        d[s[i] - 'A']++;
    }
    int pre = -1;
    vector < char > ans;
    for (int i = 0; i < s.size(); i++) {
        int ok = 0, ma = 0, cur = 0;
        for (int j = 25; j >= 0; j--) {
            if (d[ma] < d[j]) {
                ma = j;
            }
            if (pre != j && d[j]) {
                cur = j;
            }
        }
        if (d[ma] * 2 > s.size() - i + 1) {
            cout << -1 << "\n";
            return;
        }
        if (d[ma] * 2 == s.size() - i + 1) {
            cur = ma;
        }
        d[cur]--;
        pre = cur;
        ans.push_back((char)(cur + 'A'));
    }
    for (char c : ans) {
        cout << c;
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
