#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n,q;if(scanf("%d %d",&n,&q)!=2)return 0;
std::vector<long long> L(n),R(n);
for(int i=0;i<n;i++){scanf("%lld %lld",&L[i],&R[i]);}
std::sort(L.begin(),L.end()); std::sort(R.begin(),R.end());
for(int j=0;j<q;j++){long long s,e;scanf("%lld %lld",&s,&e);
 long long a=std::upper_bound(R.begin(),R.end(),s)-R.begin();
 long long b=L.end()-std::lower_bound(L.begin(),L.end(),e);
 printf("%lld\n",a+b);}
return 0;}
