#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int M,N;
    while(scanf("%d %d",&M,&N)==2){
        if(M==0 && N==0) break;
        vector<ll> rowBest(M);
        for(int i=0;i<M;i++){
            ll prev2=0, prev1=0;
            for(int j=0;j<N;j++){
                ll v; scanf("%lld",&v);
                ll cur=max(prev1, prev2+v);
                prev2=prev1; prev1=cur;
            }
            rowBest[i]=prev1;
        }
        ll f0=0, f1=0;
        for(int i=0;i<M;i++){
            ll nf=max(f1, f0+rowBest[i]);
            f0=f1; f1=nf;
        }
        printf("%lld\n", f1);
    }
    return 0;
}
