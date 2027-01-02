#include <cstdio>
#include <algorithm>
int main(){int n;long long x;scanf("%d %lld",&n,&x);static long long a[100005];for(int i=0;i<n;i++)scanf("%lld",&a[i]);std::sort(a,a+n);printf(std::binary_search(a,a+n,x)?"Yes\n":"No\n");return 0;}
