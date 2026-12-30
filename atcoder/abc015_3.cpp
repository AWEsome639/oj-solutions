#include <cstdio>
int N,K;int T[6][6];
int dfs(int i,int x){if(i==N)return x==0;for(int j=0;j<K;j++)if(dfs(i+1,x^T[i][j]))return 1;return 0;}
int main(){scanf("%d %d",&N,&K);for(int i=0;i<N;i++)for(int j=0;j<K;j++)scanf("%d",&T[i][j]);printf(dfs(0,0)?"Found\n":"Nothing\n");return 0;}
