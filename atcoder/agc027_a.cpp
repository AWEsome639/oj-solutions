#include <cstdio>
#include <algorithm>
#include <vector>
int main(){int n;long long x;if(scanf("%d %lld",&n,&x)!=2)return 0;std::vector<long long>a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
std::sort(a.begin(),a.end());int cnt=0;
for(int i=0;i<n;i++){if(x>=a[i]){x-=a[i];cnt++;}else break;}
if(cnt==n&&x>0)cnt--;printf("%d\n",cnt);return 0;}
