#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; long long t;
    if(scanf("%d %lld",&n,&t)!=2) return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    int h=n/2;
    vector<long long> s1,s2;
    for(int m=0;m<(1<<h);m++){ long long s=0; for(int i=0;i<h;i++) if(m>>i&1) s+=a[i]; if(s<=t) s1.push_back(s); }
    int h2=n-h;
    for(int m=0;m<(1<<h2);m++){ long long s=0; for(int i=0;i<h2;i++) if(m>>i&1) s+=a[h+i]; if(s<=t) s2.push_back(s); }
    sort(s2.begin(),s2.end());
    long long ans=0;
    for(long long x: s1){
        long long need=t-x;
        auto it=upper_bound(s2.begin(),s2.end(),need);
        if(it!=s2.begin()){ --it; ans=max(ans,x+*it); }
    }
    printf("%lld\n",ans);
    return 0;
}
