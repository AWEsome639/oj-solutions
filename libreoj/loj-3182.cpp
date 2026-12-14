#include <bits/stdc++.h>
using namespace std;
struct Ev {
    int type; // 0 computer, 1 order
    int c;
    long long f;
    long long v;
};
vector<Ev> ev;
int main(){
    int n; scanf("%d",&n);
    int totalC=0;
    for(int i=0;i<n;i++){
        int c; long long f,v;
        scanf("%d %lld %lld",&c,&f,&v);
        ev.push_back({0,c,f,v});
        totalC+=c;
    }
    int m; scanf("%d",&m);
    for(int i=0;i<m;i++){
        int c; long long f,v;
        scanf("%d %lld %lld",&c,&f,&v);
        ev.push_back({1,c,f,v});
    }
    sort(ev.begin(),ev.end(),[](const Ev&a,const Ev&b){
        if(a.f!=b.f) return a.f>b.f;
        return a.type<b.type; // computers first on tie
    });
    const long long NEG = LLONG_MIN/4;
    vector<long long> dp(totalC+1, NEG), ndp(totalC+1, NEG);
    dp[0]=0;
    int curMax=0;
    for(const Ev& e: ev){
        fill(ndp.begin(),ndp.end(),NEG);
        if(e.type==0){
            for(int x=0;x<=curMax;x++){
                if(dp[x]==NEG) continue;
                // skip
                ndp[x]=max(ndp[x],dp[x]);
                // buy
                if(x+e.c<=totalC) ndp[x+e.c]=max(ndp[x+e.c],dp[x]-e.v);
            }
            curMax=min(totalC,curMax+e.c);
        } else {
            for(int x=0;x<=curMax;x++){
                if(dp[x]==NEG) continue;
                // skip order
                ndp[x]=max(ndp[x],dp[x]);
                // accept
                if(x>=e.c) ndp[x-e.c]=max(ndp[x-e.c],dp[x]+e.v);
            }
        }
        dp.swap(ndp);
    }
    long long ans=0;
    for(int x=0;x<=curMax;x++) if(dp[x]>ans) ans=dp[x];
    printf("%lld\n",ans);
    return 0;
}
// Time: O((n+m)*C), Memory: O(C)
