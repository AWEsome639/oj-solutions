#include <bits/stdc++.h>
static int d[1505][1505];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
for(int i=0;i<N;i++){int a,b,c,dd;scanf("%d %d %d %d",&a,&b,&c,&dd);
 d[a][b]++;d[c][dd]++;d[a][dd]--;d[c][b]--;}
long long area=0;
for(int i=0;i<=1500;i++)for(int j=0;j<=1500;j++){
 if(i>0)d[i][j]+=d[i-1][j];
 if(j>0)d[i][j]+=d[i][j-1];
 if(i>0&&j>0)d[i][j]-=d[i-1][j-1];
 if(d[i][j]>0)area++;}
printf("%lld\n",area);return 0;}
