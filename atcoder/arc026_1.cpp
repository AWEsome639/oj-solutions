#include <cstdio>
#include <algorithm>
using namespace std;
int main(){long long n,a,b;if(scanf("%lld %lld %lld",&n,&a,&b)!=3)return 0;long long k=min(5LL,n);long long save=max(0LL,(a-b))*k;printf("%lld\n", n*a-save);return 0;}
