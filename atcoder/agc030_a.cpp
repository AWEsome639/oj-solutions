#include <cstdio>
#include <algorithm>
using namespace std;
int main(){long long a,b,c;if(scanf("%lld %lld %lld",&a,&b,&c)!=3)return 0;printf("%lld\n", b+min(c,a+b+1));return 0;}
