//problem "test"
//created in 13:26:48 - Sun 07/09/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int ans[N];

void solve() {
    int n;
    cin >> n;
    vector < int > s;
    s.push_back(1);
    for (int i = 2; i <= n; i++) {
        int l = 0, r = s.size() - 1, ans = s.size();
        s.push_back(i);
        while (l <= r) {
            int mid = (l + r) / 2;
            cout << "? " << s[mid] << " " << i << endl;
            string str;
            cin >> str;
            if (str == "YES") {
                l = mid + 1;
            }   
            else {
                r = mid - 1;
                ans = mid;
            }
        }
        for (int j = s.size() - 1; j > ans; j--) {
            s[j] = s[j - 1];
        }
        s[ans] = i;
    }
    cout << "! ";
    for (int i = 0; i < s.size(); i++) {
        ans[s[i]] = i + 1;
    }
    for (int i = 1; i <= n; i++) {
        cout << ans[i] << " ";
    }
    cout << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    // #define task "test"
    // if(fopen(task ".inp", "r")) {
    //     freopen(task ".inp", "r", stdin);
    //     freopen(task ".out", "w", stdout);
    // }
    int test = 1;
    while (test--) {
        solve();
    }
}
