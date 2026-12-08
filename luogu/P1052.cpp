#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
int main(){long long L;int S,T,M;if(scanf("%lld",&L)!=1)return 0;if(scanf("%d %d %d",&S,&T,&M)!=3)return 0;
static long long st[128];for(int i=0;i<M;i++)scanf("%lld",&st[i]);
std::sort(st,st+M);
if(S==T){int c=0;for(int i=0;i<M;i++)if(st[i]%S==0)c++;printf("%d\n",c);return 0;}
const int CAP=2520;long long pos=0,last=0;std::vector<int> stones;
for(int i=0;i<M;i++){long long d=st[i]-last;if(d>CAP)d=CAP;pos+=d;last=st[i];stones.push_back((int)pos);}
long long end=pos+CAP; // enough room after last stone
std::vector<int> isStone(end+2,0);for(int p:stones)if(p<=end)isStone[p]=1;
const int INF=1e9;std::vector<int> dp(end+2,INF);dp[0]=0;
for(int i=1;i<=end;i++){for(int j=S;j<=T;j++){if(i-j<0)continue;dp[i]=std::min(dp[i],dp[i-j]+isStone[i]);}}
int best=INF;for(int i=(int)pos;i<=end;i++)best=std::min(best,dp[i]);
printf("%d\n",best);return 0;}
