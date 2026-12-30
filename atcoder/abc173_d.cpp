#include <cstdio>
#include <algorithm>
#include <functional>
typedef long long ll;
int main(){int n;scanf("%d",&n);ll a[200005];for(int i=0;i<n;i++)scanf("%lld",&a[i]);std::sort(a,a+n,std::greater<ll>());ll ans=0;for(int i=1;i<n;i++)ans+=a[i/2];printf("%lld\n",ans);return 0;}
