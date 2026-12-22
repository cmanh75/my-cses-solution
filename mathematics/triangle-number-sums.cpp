#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;
static bool isPerfectSquare(i128 x) {
if (x < 0) return false;
long double d = sqrt((long double)x);
long long r = (long long)floor(d);
auto sq = [&](long long v) -> i128 { return (i128)v * v; };
while (sq(r + 1) <= x) ++r;
while (sq(r) > x) --r;
return sq(r) == x;
}
static bool isTriangular(long long n) {
// n is triangular iff 8n+1 is a perfect square and that square is odd
i128 x = (i128)8 * n + 1;
if (!isPerfectSquare(x)) return false;
long long r = (long long) sqrt((long double)x);
// fix r in case of tiny floating error
while ((i128)(r + 1) * (r + 1) <= x) ++r;
while ((i128)r * r > x) --r;
if (((r - 1) & 1LL) != 0) return false; // (r-1) must be even
long long k = (r - 1) / 2;
return (i128)k * (k + 1) / 2 == n;
}
static bool isSumOfTwoTriangular(long long n, const vector<long long>& tri) {
size_t i = 0, j = tri.size() - 1;
while (i <= j) {
long long s = tri[i] + tri[j];
if (s == n) return true;
if (s < n) ++i;
else --j;
}
return false;
}
int main() {
ios::sync_with_stdio(false);
cin.tie(nullptr);
int t;
cin >> t;
vector<long long> ns(t);
long long maxN = 0;
for (int i = 0; i < t; i++) {
cin >> ns[i];
maxN = max(maxN, ns[i]);
}
// Precompute triangular numbers up to maxN
vector<long long> tri;
for (long long k = 1;; k++) {
i128 val = (i128)k * (k + 1) / 2;
if (val > maxN) break;
tri.push_back((long long)val);
}
for (long long n : ns) {
if (isTriangular(n)) {
cout << 1 << "\n";
} else if (!tri.empty() && isSumOfTwoTriangular(n, tri)) {
cout << 2 << "\n";
} else {
cout << 3 << "\n";
}
}
return 0;
}
