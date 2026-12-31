#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){int Hh,W,K;scanf("%d %d %d",&Hh,&W,&K);K--;
 vector<vector<char>>pat;
 for(int mask=0;mask<(1<<(W-1));mask++){
  bool ok=true;for(int i=0;i+1<W-1;i++)if((mask>>i&1)&&(mask>>(i+1)&1))ok=false;
  if(ok){vector<char>v(W,0);for(int i=0;i<W-1;i++)if(mask>>i&1){v[i]=1;v[i+1]=-1;}pat.push_back(v);}}
 long long T[8][8]={0};
 for(auto&v:pat)for(int j=0;j<W;j++){int to=j;if(v[j]==1)to=j+1;else if(v[j]==-1)to=j-1;T[j][to]++;}
 long long vec[8]={0},res[8]={0};res[0]=1;
 for(int step=0;step<Hh;step++){for(int j=0;j<W;j++)vec[j]=0;
  for(int j=0;j<W;j++){if(!res[j])continue;for(int k=0;k<W;k++)if(T[j][k])vec[k]=(vec[k]+res[j]*(T[j][k]%MOD))%MOD;}
  for(int j=0;j<W;j++)res[j]=vec[j];}
 printf("%lld\n",res[K]%MOD);return 0;}
