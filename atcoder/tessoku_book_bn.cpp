#include <bits/stdc++.h>
int par[100005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;for(int i=1;i<=N;i++)par[i]=i;
while(Q--){int t,u,v;scanf("%d %d %d",&t,&u,&v);
 if(t==1){int a=find(u),b=find(v);if(a!=b)par[a]=b;}
 else printf(find(u)==find(v)?"Yes\n":"No\n");}
return 0;}
