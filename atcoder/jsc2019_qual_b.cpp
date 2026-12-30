#include <cstdio>
#include <vector>
using namespace std;
const long long MOD=1000000007LL;
int main(){int n;long long k;if(scanf("%d %lld",&n,&k)!=2)return 0;
vector<long long>a(n);
for(int i=0;i<n;i++)scanf("%lld",&a[i]);
long long inv0=0;
for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(a[i]>a[j])inv0++;
long long D=0;
for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(a[i]>a[j])D++;
inv0%=MOD;D%=MOD;
long long km=k%MOD;
long long c2=((km*((k-1)%MOD))%MOD)*((MOD+1)/2)%MOD;
long long ans=(km*inv0%MOD + c2*D%MOD)%MOD;
printf("%lld\n",ans);
return 0;}
