#include <bits/stdc++.h>
static int s[1502][1502];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
for(int i=0;i<N;i++){int x,y;scanf("%d %d",&x,&y);s[x][y]++;}
for(int i=1;i<=1500;i++)for(int j=1;j<=1500;j++)s[i][j]+=s[i-1][j]+s[i][j-1]-s[i-1][j-1];
int Q;if(scanf("%d",&Q)!=1)return 0;
while(Q--){int a,b,c,d;scanf("%d %d %d %d",&a,&b,&c,&d);
 printf("%d\n",s[c][d]-s[a-1][d]-s[c][b-1]+s[a-1][b-1]);}
return 0;}
