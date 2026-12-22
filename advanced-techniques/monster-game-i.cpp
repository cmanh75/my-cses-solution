//problem "test"
//created in 09:49:25 - Thu 13/11/2025
#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;

int n, x, s[N], f[N];

struct line {
    int x;
    long long y;
    long long get(int a) {
        return 1ll * a * x + y;
    }
};

bool badline(line a, line b, line c) {
    return 1ll * (a.y - b.y) * (c.x - a.x) >= 1ll * (a.y - c.y) * (b.x - a.x);
}

struct cht {
    vector < line > s;

    void add(line a) {
        while (s.size() > 1 && badline(s[s.size() - 2], s.back(), a)) {
            s.pop_back();
        }
        s.push_back(a);
    }

    long long bs(int x) {
        int l = 0, r = s.size() - 2, ans = s.size() - 1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (s[mid].get(x) <= s[mid + 1].get(x)) {
                ans = mid, r = mid - 1;
            }
            else {
                l = mid + 1;
            }
        }
        return s[ans].get(x);
    }

};

void solve() {
    cin >> n >> x;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> f[i];
    }
    cht w;
    w.add({x, 0});
    for (int i = 1; i < n; i++) {
        long long z = w.bs(s[i]);
        w.add({f[i], z});
    }
    cout << w.bs(s[n]);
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
