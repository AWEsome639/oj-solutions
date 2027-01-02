#include <cstdio>
#include <vector>
#include <algorithm>
int main(){long long n;scanf("%lld",&n);std::vector<long long> v;for(long long i=1;i*i<=n;i++){if(n%i==0){v.push_back(i);if(i!=n/i)v.push_back(n/i);}}std::sort(v.begin(),v.end());for(size_t i=0;i<v.size();i++)printf("%lld\n",v[i]);return 0;}
