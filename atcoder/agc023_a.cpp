#include <cstdio>
#include <unordered_map>
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
 std::unordered_map<long long,long long> mp; mp.reserve(400007); mp[0]=1;
 long long s=0, ans=0;
 for(int i=0;i<n;i++){ long long a; scanf("%lld",&a); s+=a; ans += mp[s]; mp[s]++; }
 printf("%lld\n",ans); return 0;}
