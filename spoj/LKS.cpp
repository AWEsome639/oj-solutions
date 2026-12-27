#include <bits/stdc++.h>
using namespace std;
int main(){
    int K,N;
    if(scanf("%d %d",&K,&N)!=2) return 0;
    vector<pair<int,int>> items;
    long long base=0, sumW=0, sumV=0;
    int g=0;
    for(int i=0;i<N;i++){
        long long v,w;
        scanf("%lld %lld",&v,&w);
        if(w==0){ base+=v; continue; }
        if(w>K) continue;
        items.push_back({(int)v,(int)w});
        sumW+=w; sumV+=v;
        g=__gcd(g,(int)w);
    }
    if(items.empty()){ printf("%lld\n", base); return 0; }
    if(sumW<=K){ printf("%lld\n", base+sumV); return 0; }
    if(g>1){
        K/=g;
        for(auto &it: items) it.second/=g;
    }
    vector<int> dp(K+1,0);
    for(auto &it: items){
        int v=it.first, w=it.second;
        for(int j=K;j>=w;j--){
            int cand=dp[j-w]+v;
            if(cand>dp[j]) dp[j]=cand;
        }
    }
    printf("%lld\n", base+dp[K]);
    return 0;
}
