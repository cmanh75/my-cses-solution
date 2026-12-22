#include<bits/stdc++.h>
using namespace std;
long long i,n,a[1000000],ans;
void solve() {
    cin>>n;
    for (i=1;i<=n;i++) {
        cin>>a[i];
    }
    for (i=2;i<=n;i++) {
        if (a[i]<a[i-1]) {
            ans+=a[i-1]-a[i];
            a[i]=a[i-1];
        }
    }
    cout<<ans;
}
int main() {
    solve();
}
