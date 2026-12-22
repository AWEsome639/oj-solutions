#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int par[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int>U(M+1),V(M+1);for(int i=1;i<=M;i++)scanf("%d %d",&U[i],&V[i]);
 for(int i=1;i<=N;i++)par[i]=i;
 vector<unsigned char> cut(M+1,0);int c=N;
 for(int i=M;i>=1;i--){int a=find(U[i]),b=find(V[i]);if(a==b)continue;if(c>2){par[a]=b;c--;}else{cut[i]=1;}}
 ll ans=0,p=1;
 for(int i=1;i<=M;i++){p=p*2%MOD;if(cut[i])ans=(ans+p)%MOD;}
 printf("%lld\n",ans);return 0;}
