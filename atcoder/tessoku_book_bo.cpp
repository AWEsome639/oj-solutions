#include <bits/stdc++.h>
typedef long long ll;int par[100005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
struct Ed{int a,b;ll c;};
bool cmp(const Ed&x,const Ed&y){return x.c<y.c;}
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;for(int i=1;i<=N;i++)par[i]=i;
std::vector<Ed> es(M);
for(int i=0;i<M;i++){int a,b;ll c;scanf("%d %d %lld",&a,&b,&c);es[i]={a,b,c};}
std::sort(es.begin(),es.end(),cmp);
ll tot=0;for(auto&e:es){int a=find(e.a),b=find(e.b);if(a!=b){par[a]=b;tot+=e.c;}}
printf("%lld\n",tot);return 0;}
