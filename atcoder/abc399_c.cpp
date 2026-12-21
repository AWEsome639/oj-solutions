#include <bits/stdc++.h>
using namespace std;
int p[200005];
int find(int x){ while(p[x]!=x){ p[x]=p[p[x]]; x=p[x]; } return x; }
int main(){int n,m;scanf("%d %d",&n,&m);for(int i=0;i<=n;i++)p[i]=i;int comp=n;for(int i=0;i<m;i++){int u,v;scanf("%d %d",&u,&v);int a=find(u),b=find(v);if(a!=b){p[a]=b;comp--;}}printf("%d\n",m-n+comp);return 0;}
