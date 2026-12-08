#include <cstdio>
typedef long long ll;
int main(){int n;if(scanf("%d",&n)!=1)return 0;static ll a[5005],lis[5005],cnt[5005];for(int i=0;i<n;i++)scanf("%lld",&a[i]);
for(int i=0;i<n;i++){lis[i]=1;cnt[i]=1;for(int j=0;j<i;j++)if(a[j]>a[i]){if(lis[j]+1>lis[i]){lis[i]=lis[j]+1;cnt[i]=cnt[j];}else if(lis[j]+1==lis[i])cnt[i]+=cnt[j];}
 // dedup: same value at same length
 for(int j=0;j<i;j++)if(a[j]==a[i]&&lis[j]==lis[i])cnt[i]-=cnt[j];}
ll L=0,total=0;for(int i=0;i<n;i++)if(lis[i]>L)L=lis[i];
for(int i=0;i<n;i++)if(lis[i]==L){bool dup=false;for(int j=i+1;j<n;j++)if(a[j]==a[i]&&lis[j]==lis[i])dup=true;if(!dup)total+=cnt[i];}
printf("%lld %lld\n",L,total);return 0;}
