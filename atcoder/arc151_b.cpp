#include <bits/stdc++.h>
using namespace std;
static const long long MOD=998244353;
long long pw(long long b,long long e){ long long r=1; b%=MOD; while(e>0){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
int main(){
    int N; long long M;
    if(scanf("%d %lld",&N,&M)!=2) return 0;
    vector<int> P(N+1);
    for(int i=1;i<=N;i++) scanf("%d",&P[i]);
    vector<char> vis(N+1,0);
    long long cyc=0;
    for(int i=1;i<=N;i++) if(!vis[i]){ cyc++; int v=i; while(!vis[v]){ vis[v]=1; v=P[v]; } }
    long long tot=pw(M%MOD,N);
    long long eq=pw(M%MOD,cyc);
    long long inv2=(MOD+1)/2;
    long long ans=((tot-eq)%MOD+MOD)%MOD*inv2%MOD;
    printf("%lld\n",ans);
    return 0;
}
