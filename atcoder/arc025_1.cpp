#include <cstdio>
#include <algorithm>
using namespace std;
int main(){long long a[7],b[7];for(int i=0;i<7;i++)if(scanf("%lld",&a[i])!=1)return 0;for(int i=0;i<7;i++)if(scanf("%lld",&b[i])!=1)return 0;long long s=0;for(int i=0;i<7;i++)s+=max(a[i],b[i]);printf("%lld\n",s);return 0;}
