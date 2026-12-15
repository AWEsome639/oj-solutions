#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    long long base[64];                 // base[b] has highest set bit at position b
    memset(base,0,sizeof(base));

    for(int i=0;i<n;i++){
        long long x;
        if(scanf("%lld",&x)!=1) x=0;
        // insert x into the linear basis
        for(int b=62;b>=0;b--){
            if(((x>>b)&1LL)==0) continue;
            if(base[b]==0){ base[b]=x; break; }
            x ^= base[b];
        }
    }

    long long ans=0;
    // greedy from high bit to low bit
    for(int b=62;b>=0;b--){
        if(base[b]!=0 && ((ans>>b)&1LL)==0) ans ^= base[b];
    }

    printf("%lld\n",ans);
    return 0;
}
