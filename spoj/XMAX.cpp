#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    unsigned long long basis[64];
    memset(basis,0,sizeof(basis));
    for(int i=0;i<N;i++){
        unsigned long long x;
        scanf("%llu",&x);
        for(int b=63;b>=0;b--){
            if(!((x>>b)&1ULL)) continue;
            if(!basis[b]){ basis[b]=x; break; }
            x ^= basis[b];
        }
    }
    unsigned long long ans=0;
    for(int b=63;b>=0;b--){
        unsigned long long cand=ans^basis[b];
        if(cand>ans) ans=cand;
    }
    printf("%llu\n", ans);
    return 0;
}
