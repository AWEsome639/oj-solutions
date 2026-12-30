#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
const long long MOD=998244353LL;
int main(){int n;if(scanf("%d",&n)!=1)return 0;
vector<long long>a(n);
for(int i=0;i<n;i++)scanf("%lld",&a[i]);
sort(a.begin(),a.end());
long long ans=0,S=0;
for(int i=0;i<n;i++){
 ans=(ans + (a[i]%MOD)*((a[i]%MOD)%MOD)%MOD)%MOD;
 ans=(ans + (a[i]%MOD)*(S%MOD))%MOD;
 S=(S*2 + a[i])%MOD;}
printf("%lld\n",ans);
return 0;}
