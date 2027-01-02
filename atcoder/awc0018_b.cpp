#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<long long> C(M+1);
    for(int j=1;j<=M;j++) scanf("%lld",&C[j]);
    long long total=0;
    for(int i=0;i<N;i++){
        int K; if(scanf("%d",&K)!=1) return 0;
        unordered_map<int,int> cnt; cnt.reserve(K*2+10);
        for(int k=0;k<K;k++){ int p; scanf("%d",&p); cnt[p]++; }
        for(auto &kv : cnt) if((long long)kv.second<=C[kv.first]) total+=kv.second;
    }
    printf("%lld\n",total);
    return 0;
}
