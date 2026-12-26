#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        vector<pair<ll,int>> v(N);
        for(int i=0;i<N;i++){ ll h; scanf("%lld",&h); v[i]={h,i}; }
        sort(v.begin(), v.end(), [](const pair<ll,int>&a,const pair<ll,int>&b){
            if(a.first!=b.first) return a.first>b.first;
            return a.second<b.second;
        });
        ll ans=0;
        int lo=INT_MAX, hi=INT_MIN;
        for(auto &pr: v){
            ll h=pr.first; int p=pr.second;
            if(lo<=hi){
                ll d1=(ll)p-lo;
                ll d2=(ll)hi-p;
                ll d=max(llabs(d1), llabs(d2));
                // careful: farthest active index is either lo or hi
                ll dist=max(llabs((ll)p-lo), llabs((ll)p-hi));
                ans=max(ans, dist*h);
            }
            lo=min(lo,p); hi=max(hi,p);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
