#include <cstdio>
#include <cstdlib>
int main(){int n;scanf("%d",&n);static long long a[100005],dp[100005];for(int i=0;i<n;i++)scanf("%lld",a+i);dp[0]=0;dp[1]=llabs(a[1]-a[0]);for(int i=2;i<n;i++){long long x=dp[i-1]+llabs(a[i]-a[i-1]);long long y=dp[i-2]+llabs(a[i]-a[i-2]);dp[i]=x<y?x:y;}printf("%lld\n",dp[n-1]);return 0;}
