#include <cstdio>
#include <vector>
typedef long long ll;
int main(){int n;ll w;scanf("%d%lld",&n,&w);const int M=200005;std::vector<ll> d(M+2,0);for(int i=0;i<n;i++){int s,t;ll p;scanf("%d%d%lld",&s,&t,&p);d[s]+=p;d[t]-=p;}ll cur=0;for(int i=0;i<=M;i++){cur+=d[i];if(cur>w){printf("No\n");return 0;}}printf("Yes\n");return 0;}
