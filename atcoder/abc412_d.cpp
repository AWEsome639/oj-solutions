#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);int id[9][9],k=0;for(int i=1;i<=N;i++)for(int j=i+1;j<=N;j++)id[i][j]=id[j][i]=k++;
 unsigned int G=0;for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);G|=1u<<id[a][b];}
 vector<int> p(N);for(int i=0;i<N;i++)p[i]=i+1;
 unordered_set<unsigned int> masks;
 do{ vector<char> vis(N+1,0); bool ok=true;
   for(int i=1;i<=N&&ok;i++){ if(vis[i]) continue; int len=0,u=i; while(!vis[u]){vis[u]=1;len++;u=p[u-1];} if(len<3) ok=false; }
   if(!ok) continue;
   unsigned int m=0; for(int i=0;i<N;i++){int a=i+1,b=p[i]; m|=1u<<id[a][b];}
   masks.insert(m);
 }while(next_permutation(p.begin(),p.end()));
 int best=INT_MAX; for(unsigned int m:masks){int d=__builtin_popcount(m^G); if(d<best)best=d;}
 printf("%d\n",best); return 0;}
