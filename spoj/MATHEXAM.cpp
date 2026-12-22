#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int par[10005];
static int findp(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N;ll x,y,T;if(scanf("%d %lld %lld %lld",&N,&x,&y,&T)!=4)return 0;int M;scanf("%d",&M);for(int i=1;i<=N;i++)par[i]=i;int comps=N;for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);int ra=findp(a),rb=findp(b);if(ra!=rb){par[rb]=ra;comps--;}}ll total=(ll)comps*x+(ll)(N-comps)*y;puts(total<=T?"YES":"NO");return 0;}
