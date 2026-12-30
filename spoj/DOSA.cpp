#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n; if(scanf("%d",&n)!=1)return 0; std::vector<int> v; v.reserve(n);
 for(int i=0;i<n;i++){long long a;scanf("%lld",&a); long long b=a-(long long)i; if(b>=1) v.push_back((int)std::min(b,(long long)2000000000LL));}
 std::vector<int> tail; for(size_t k=0;k<v.size();k++){int x=v[k]; std::vector<int>::iterator it=std::upper_bound(tail.begin(),tail.end(),x); if(it==tail.end()) tail.push_back(x); else *it=x;}
 printf("%d\n", n-(int)tail.size()); return 0;}
