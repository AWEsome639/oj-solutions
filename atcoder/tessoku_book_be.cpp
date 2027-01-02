#include <bits/stdc++.h>
int up[31][100005];
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;
for(int i=1;i<=N;i++){int a;scanf("%d",&a);up[0][i]=a;}
for(int j=1;j<=30;j++)for(int i=1;i<=N;i++)up[j][i]=up[j-1][up[j-1][i]];
while(Q--){int x;long long y;scanf("%d %lld",&x,&y);int cur=x;
 for(int j=30;j>=0;j--)if((y>>j)&1LL)cur=up[j][cur];
 printf("%d\n",cur);}
return 0;}
