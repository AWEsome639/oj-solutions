#include <bits/stdc++.h>
using namespace std;
static int im[1001][1001];
long long ans[100001];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 for(int i=0;i<N;i++){int lx,ly,rx,ry;scanf("%d %d %d %d",&lx,&ly,&rx,&ry);
  im[ly][lx]++;im[ry][lx]--;im[ly][rx]--;im[ry][rx]++;} 
 for(int i=0;i<1000;i++)for(int j=0;j<1000;j++){
   if(i)im[i][j]+=im[i-1][j];
   if(j)im[i][j]+=im[i][j-1];
   if(i&&j)im[i][j]-=im[i-1][j-1];
   ans[im[i][j]]++;
 }
 for(int k=1;k<=N;k++)printf("%lld\n",ans[k]);
 return 0;}
