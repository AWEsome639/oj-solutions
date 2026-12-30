#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;int best=1<<30;for(long long w=1;w*w<=n;w++){long long h=n/w;long long cost=(h-w)+(n-w*h);if(cost<best)best=(int)cost;}printf("%d\n",best);return 0;}
