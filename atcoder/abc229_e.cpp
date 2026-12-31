#include <bits/stdc++.h>
using namespace std;
int p[200005];
int f(int x){while(p[x]!=x)x=p[x]=p[p[x]];return x;}
int main(){int N,M;scanf("%d %d",&N,&M);
vector<vector<int>> g(N+1);
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
for(int i=1;i<=N;i++)p[i]=i;
vector<int> ans(N+1,0);int comp=0;
for(int i=N;i>=1;i--){comp++;
 for(int j:g[i])if(j>i){int a=f(i),b=f(j);if(a!=b){p[a]=b;comp--;}}
 ans[i-1]=comp;}
ans[N]=0;
for(int i=1;i<=N;i++)printf("%d\n",ans[i]);
return 0;}
