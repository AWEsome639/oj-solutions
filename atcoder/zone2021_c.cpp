#include <bits/stdc++.h>
using namespace std;
int n; vector<array<long long,5>> a;
int mn[32];
bool ok(long long x){
    fill(mn,mn+32,100);
    mn[0]=0;
    for(int i=0;i<n;i++){
        int m=0;
        for(int k=0;k<5;k++) if(a[i][k]>=x) m|=1<<k;
        int nd[32]; for(int k=0;k<32;k++) nd[k]=mn[k];
        for(int k=0;k<32;k++) if(mn[k]+1<nd[k|m]) nd[k|m]=mn[k]+1;
        for(int k=0;k<32;k++) mn[k]=min(mn[k],nd[k]);
    }
    return mn[31]<=3;
}
int main(){
    scanf("%d",&n); a.resize(n);
    long long lo=0,hi=0;
    for(int i=0;i<n;i++){ for(int k=0;k<5;k++){ scanf("%lld",&a[i][k]); } }
    // upper bound: max sum
    hi=0;
    for(int i=0;i<n;i++){ long long s=0; for(int k=0;k<5;k++) s+=a[i][k]; hi=max(hi,s); }
    while(lo<hi){
        long long mid=(lo+hi+1)/2;
        if(ok(mid)) lo=mid; else hi=mid-1;
    }
    printf("%lld\n",lo);
    return 0;
}
