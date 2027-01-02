#include <bits/stdc++.h>
typedef long long ll;const ll MOD=1000000007LL;
int K;ll N;int SZ;
ll T[16][16],R[16][16],Tm[16][16];
void dfs(int st,int col,int nxt,int row){
  if(row==K){T[st][nxt]=(T[st][nxt]+1)%MOD;return;}
  if((col>>row)&1){dfs(st,col,nxt,row+1);return;}
  dfs(st,col|(1<<row),nxt|(1<<row),row+1);
  if(row+1<K && !((col>>(row+1))&1)) dfs(st,col|(1<<row)|(1<<(row+1)),nxt,row+2);
}
int main(){scanf("%d %lld",&K,&N);SZ=1<<K;
for(int i=0;i<SZ;i++)dfs(i,i,0,0);
for(int i=0;i<SZ;i++)for(int j=0;j<SZ;j++)R[i][j]=(i==j);
ll e=N;
while(e>0){
  if(e&1){for(int i=0;i<SZ;i++)for(int j=0;j<SZ;j++){ll s=0;for(int k=0;k<SZ;k++)s=(s+R[i][k]*T[k][j])%MOD;Tm[i][j]=s;}
    for(int i=0;i<SZ;i++)for(int j=0;j<SZ;j++)R[i][j]=Tm[i][j];}
  e>>=1;
  if(e){for(int i=0;i<SZ;i++)for(int j=0;j<SZ;j++){ll s=0;for(int k=0;k<SZ;k++)s=(s+T[i][k]*T[k][j])%MOD;Tm[i][j]=s;}
    for(int i=0;i<SZ;i++)for(int j=0;j<SZ;j++)T[i][j]=Tm[i][j];}
}
printf("%lld\n",R[0][0]);return 0;}
