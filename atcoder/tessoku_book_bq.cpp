#include <bits/stdc++.h>
int N;char C[155][155];int matchL[155];bool used[155];
bool dfs(int v){for(int u=1;u<=N;u++)if(C[v][u-1]=='#'&&!used[u]){used[u]=true;
  if(matchL[u]==0||dfs(matchL[u])){matchL[u]=v;return true;}}
 return false;}
int main(){if(scanf("%d",&N)!=1)return 0;for(int i=1;i<=N;i++)scanf("%s",C[i]);
int res=0;for(int v=1;v<=N;v++){for(int u=1;u<=N;u++)used[u]=false;if(dfs(v))res++;}
printf("%d\n",res);return 0;}
