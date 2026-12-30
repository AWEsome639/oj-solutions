#include <cstdio>
#include <algorithm>
using namespace std;
int main(){long long n,x;if(scanf("%lld %lld",&n,&x)!=2)return 0;printf("%lld\n",min(x-1,n-x));return 0;}
