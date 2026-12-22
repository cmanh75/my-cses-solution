#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1'000'000'007;

struct DSU {
    int n;
    vector<int> p, r;
    DSU(int n=0): n(n), p(n+1), r(n+1,0) { for(int i=1;i<=n;i++) p[i]=i; }
    int find(int x){ return p[x]==x?x:p[x]=find(p[x]); }
    void unite(int a,int b){
        a=find(a); b=find(b);
        if(a==b) return;
        if(r[a]<r[b]) swap(a,b);
        p[b]=a;
        if(r[a]==r[b]) r[a]++;
    }
};

ll modpow(ll a, ll e){
    ll r = 1;
    a %= MOD;
    while(e>0){
        if(e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if(!(cin >> n >> m)) return 0;
    DSU dsu(n);
    for(int i=0;i<m;i++){
        int u,v; cin >> u >> v;
        dsu.unite(u,v);
    }
    vector<char> seen(n+1, 0);
    int components = 0;
    for(int i=1;i<=n;i++){
        int rt = dsu.find(i);
        if(!seen[rt]){ seen[rt] = 1; components++; }
    }
    long long exponent = 1LL * m - n + components; // non-negative
    cout << modpow(2, exponent) << '\n';
    return 0;
}
