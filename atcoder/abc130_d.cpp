#include <cstdio>
int main(){int n;long long K;scanf("%d %lld",&n,&K);static long long a[100005];for(int i=0;i<n;i++)scanf("%lld",a+i);long long ans=0,sum=0;int l=0;for(int r=0;r<n;r++){sum+=a[r];while(sum>=K){ans+=n-r;sum-=a[l];l++;}}printf("%lld\n",ans);return 0;}
