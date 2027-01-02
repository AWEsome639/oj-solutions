#include <bits/stdc++.h>
using namespace std;
static char g[1005][1005];
int main(){int N,M,K; if(scanf("%d %d %d",&N,&M,&K)!=3)return 0;
 for(int i=1;i<=N;i++) for(int j=1;j<=M;j++) g[i][j]='#';
 for(int i=0;i<K;i++){int r,c; scanf("%d %d",&r,&c); g[r][c]='.';}
 for(int i=1;i<=N;i++){ g[i][M+1]=0; puts(&g[i][1]); }
 return 0;}
