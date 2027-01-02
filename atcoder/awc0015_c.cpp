#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    unordered_map<long long,long long> cntP, cntPQ;
    cntP.reserve(N*2+10); cntPQ.reserve(N*2+10);
    for(int i=0;i<N;i++){
        long long p,q; scanf("%lld %lld",&p,&q);
        cntP[p]++; cntPQ[p*100001LL+q]++;
    }
    long long ans=0;
    for(auto &kv : cntP){ long long c=kv.second; ans += c*(c-1)/2; }
    for(auto &kv : cntPQ){ long long c=kv.second; ans -= c*(c-1)/2; }
    printf("%lld\n",ans);
    return 0;
}
