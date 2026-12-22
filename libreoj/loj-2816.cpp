#include <bits/stdc++.h>
using namespace std;
int par[400005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int n,m,q;if(scanf("%d %d %d",&n,&m,&q)!=3)return 0;for(int i=0;i<n+m;i++)par[i]=i;
 for(int i=0;i<q;i++){int r,c;scanf("%d %d",&r,&c);int a=find(r-1),b=find(n+c-1);if(a!=b)par[a]=b;}
 int comps=0;for(int i=0;i<n+m;i++)if(find(i)==i)comps++;
 printf("%d\n",comps-1);return 0;}
