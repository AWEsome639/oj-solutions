#include <cstdio>
int main(){int n;scanf("%d",&n);long long cmax=0,cmin=0,ms=0,mn=0;for(int i=0;i<n;i++){int x;scanf("%d",&x);long long v=(x==0)?1:-1;cmax=(cmax>0?cmax:0)+v;if(cmax>ms)ms=cmax;cmin=(cmin<0?cmin:0)+v;if(cmin<mn)mn=cmin;}printf("%lld\n",ms-mn+1);return 0;}
