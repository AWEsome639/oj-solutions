#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        vector<ll> A(N);
        ll tot=0;
        for(int i=0;i<N;i++){ scanf("%lld",&A[i]); tot+=A[i]; }
        ll q=tot/N, r=tot%N;
        ll suf=0; bool ok=true;
        for(int k=1;k<=N;k++){
            suf+=A[N-k];
            ll need = (ll)k*q + min((ll)k, r);
            if(suf<need){ ok=false; break; }
        }
        puts(ok?"Yes":"No");
    }
    return 0;
}
