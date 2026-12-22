#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n+1);
    for(int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> pref(n+1);
    for(int i = 1; i <= n; i++) pref[i] = pref[i-1] + a[i];

    auto sum = [&](int l, int r) {
        return pref[r] - pref[l-1];
    };

    static long long dp[5001][5001];
    static int opt[5001][5001];

    for(int i = 1; i <= n; i++){
        dp[i][i] = 0;
        opt[i][i] = i;
    }

    for(int len = 2; len <= n; len++){
        for(int i = 1; i + len - 1 <= n; i++){
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;

            int start = opt[i][j-1];
            int end = opt[i+1][j];
            if(start > end) swap(start, end);

            for(int k = start; k <= end; k++){
                long long val = dp[i][k] + dp[k+1][j] + sum(i,j);
                if(val < dp[i][j]) {
                    dp[i][j] = val;
                    opt[i][j] = k;
                }
            }
        }
    }

    cout << dp[1][n] << "\n";
    return 0;
}
