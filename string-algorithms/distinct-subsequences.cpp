#include<bits/stdc++.h>
using namespace std;

const int mod = 1e9 + 7;
const int N = 5e5 + 5;

map < char, int > last;
int dp[N];

int main() {
    string s;
    cin >> s;
    int n = s.size();
    s = " " + s;
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1] * 2 % mod;
        if (last.count(s[i])) {
            dp[i] = (dp[i] - dp[last[s[i]] - 1] + mod) % mod;
        }
        last[s[i]] = i;
    }
    cout << (dp[n] - 1 + mod) % mod;
}
