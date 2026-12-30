#include <cstdio>
#include <algorithm>
#include <vector>
typedef long long ll;
int main(){int n;scanf("%d",&n);std::vector<ll> a(n),b(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);for(int i=0;i<n;i++)scanf("%lld",&b[i]);ll sa=0,sb=0;for(int i=0;i<n;i++){sa+=a[i];sb+=b[i];}if(sa<sb){printf("-1\n");return 0;}std::vector<ll> sur;ll need=0;int cnt=0;for(int i=0;i<n;i++){if(a[i]<b[i]){need+=b[i]-a[i];cnt++;}else if(a[i]>b[i])sur.push_back(a[i]-b[i]);}std::sort(sur.begin(),sur.end(),std::greater<ll>());ll got=0;int extra=0;for(size_t i=0;i<sur.size()&&got<need;i++){got+=sur[i];extra++;}printf("%d\n",cnt+extra);return 0;}
