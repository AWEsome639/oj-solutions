#include <cstdio>
#include <algorithm>
using namespace std;
int main(){long long a,b,c;if(scanf("%lld %lld %lld",&a,&b,&c)!=3)return 0;printf("%lld\n",c/ min(a,b));return 0;}
