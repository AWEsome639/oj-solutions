#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long a[100005],b[100005];
for(int i=0;i<n;i++)scanf("%lld %lld",&a[i],&b[i]);
long long add=0,ans=0;
for(int i=n-1;i>=0;i--){long long cur=a[i]+add;long long t=(b[i]-(cur%b[i]))%b[i];ans+=t;add+=t;}
printf("%lld\n",ans);return 0;}
