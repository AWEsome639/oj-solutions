#include <cstdio>
#include <numeric>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long l=1;for(long long i=2;i<=n;i++)l=std::lcm(l,i);printf("%lld\n",l+1);return 0;}
