#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,K;ll C,T;scanf("%d %lld %lld %d",&n,&C,&T,&K);
vector<ll> a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
ll limit=T/C;ll sum=0,ans=0;int j=0;
for(int l=0;l<n;l++){
if(j<l){j=l;sum=0;}
while(j<n&&sum+a[j]<=limit){sum+=a[j];j++;}
int lo=l+K-1,hi=j-1;
if(hi>=lo)ans+=(ll)(hi-lo+1);
sum-=a[l];
}
printf("%lld\n",ans);return 0;}
