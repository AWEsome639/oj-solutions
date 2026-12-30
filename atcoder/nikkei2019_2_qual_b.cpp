#include <cstdio>
#include <vector>
using namespace std;
const long long MOD=998244353LL;
int main(){int n;if(scanf("%d",&n)!=1)return 0;
vector<long long> d(n);int mx=0;
for(int i=0;i<n;i++){scanf("%lld",&d[i]);if(d[i]>mx)mx=(int)d[i];}
vector<long long> cnt(mx+2,0);
for(int i=0;i<n;i++)cnt[d[i]]++;
if(d[0]!=0){printf("0\n");return 0;}
if(cnt[0]!=1){printf("0\n");return 0;}
long long ans=1;
for(int k=1;k<=mx;k++){
 if(cnt[k]==0){ans=0;break;}
 long long base=cnt[k-1]%MOD;
 for(long long t=0;t<cnt[k];t++)ans=ans*base%MOD;}
printf("%lld\n",ans);
return 0;}
