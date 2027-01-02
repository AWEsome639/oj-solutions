#include <bits/stdc++.h>
int par[100005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;for(int i=1;i<=N;i++)par[i]=i;
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);int ra=find(a),rb=find(b);if(ra!=rb)par[ra]=rb;}
int comp=0;for(int i=1;i<=N;i++)if(find(i)==i)comp++;
printf(comp==1?"The graph is connected.\n":"The graph is not connected.\n");return 0;}
