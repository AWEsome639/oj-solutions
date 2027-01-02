#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<ll> S(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&S[i]);
    for(int j=0;j<M;j++){
        int t; ll p; scanf("%d %lld",&t,&p);
        if(S[t] >= p) S[t] -= p;
    }
    int ans = 0;
    for(int i=1;i<=N;i++) if(S[i]==0) ans++;
    printf("%d\n", ans);
    return 0;
}
