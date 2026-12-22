// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

const int N = 3e5 + 5;

int n, a[N], f[N];

int main() {
	cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        int x = a[i];
        for (int j = 30; j >= 0; j--) {
            if (x >> j & 1) {
                if (f[j]) {
                    x ^= f[j];
                }
                else {
                    f[j] = x;
                    break;
                }
            }
        }
        if (x != 0) {
            ans++;
        }
    }
    cout << (1ll << ans);
}
