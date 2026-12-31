#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int par[200005]; long long ec[200005], vc[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){
    int N,M; scanf("%d %d",&N,&M);
    for(int i=1;i<=N;i++){par[i]=i;vc[i]=1;ec[i]=0;}
    for(int i=0;i<M;i++){
        int u,v; scanf("%d %d",&u,&v);
        int a=find(u),b=find(v);
        if(a==b){ ec[a]++; }
        else { par[b]=a; vc[a]+=vc[b]; ec[a]+=ec[b]+1; }
    }
    long long comp=0;
    for(int i=1;i<=N;i++) if(find(i)==i){ comp++; if(ec[i]!=vc[i]){ printf("0\n"); return 0; } }
    long long ans=1; for(int i=0;i<comp;i++) ans=ans*2%MOD;
    printf("%lld\n",ans);
    return 0;
}
