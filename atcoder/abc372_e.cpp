#include <bits/stdc++.h>
using namespace std;
int p[200005];
vector<int> lst[200005];
int f(int x){while(p[x]!=x)x=p[x]=p[p[x]];return x;}
int main(){int N,Q;scanf("%d %d",&N,&Q);
for(int i=1;i<=N;i++){p[i]=i;lst[i].assign(1,i);}
while(Q--){int t;scanf("%d",&t);
 if(t==1){int u,v;scanf("%d %d",&u,&v);int a=f(u),b=f(v);if(a!=b){vector<int>r;r.reserve(lst[a].size()+lst[b].size());
   size_t x=0,y=0;while(x<lst[a].size()&&y<lst[b].size()){if(lst[a][x]>=lst[b][y])r.push_back(lst[a][x++]);else r.push_back(lst[b][y++]);}
   while(x<lst[a].size())r.push_back(lst[a][x++]);while(y<lst[b].size())r.push_back(lst[b][y++]);
   if(r.size()>10)r.resize(10);p[b]=a;lst[a]=r;}}
 else{int v,k;scanf("%d %d",&v,&k);int a=f(v);
   if((int)lst[a].size()<k)printf("-1\n");else printf("%d\n",lst[a][k-1]);}}
return 0;}
