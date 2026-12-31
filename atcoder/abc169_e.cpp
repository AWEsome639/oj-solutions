#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    vector<long long> a(n),b(n);
    for(int i=0;i<n;i++) scanf("%lld %lld",&a[i],&b[i]);
    sort(a.begin(),a.end()); sort(b.begin(),b.end());
    long long lo,hi;
    if(n%2==1){ lo=a[n/2]; hi=b[n/2]; }
    else { lo=a[n/2-1]+a[n/2]; hi=b[n/2-1]+b[n/2]; }
    printf("%lld\n",hi-lo+1);
    return 0;
}
