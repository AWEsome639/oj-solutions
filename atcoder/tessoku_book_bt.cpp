#include <bits/stdc++.h>
int main(){int H,W,K;if(scanf("%d %d %d",&H,&W,&K)!=3)return 0;
static char g[12][105];for(int i=0;i<H;i++)scanf("%s",g[i]);
long long best=0;
for(int mask=0;mask<(1<<H);mask++){int r=__builtin_popcount(mask);if(r>K)continue;int c=K-r;
 long long T=0;std::vector<int> delta(W,0);
 for(int j=0;j<W;j++){int cb=0;for(int i=0;i<H;i++)if(!((mask>>i)&1)&&g[i][j]=='#')cb++;
  delta[j]=(H-r)-cb;}
 for(int i=0;i<H;i++)if(!((mask>>i)&1))for(int j=0;j<W;j++)if(g[i][j]=='#')T++;
 std::sort(delta.begin(),delta.end(),std::greater<int>());
 long long cells=(long long)r*W+T;
 for(int j=0;j<W&&j<c;j++)if(delta[j]>0)cells+=delta[j];
 if(cells>best)best=cells;}
printf("%lld\n",best);return 0;}
