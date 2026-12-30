#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long maxL=-1,minR=1000000000000LL;
for(int i=0;i<n;i++){long long l,r;if(scanf("%lld %lld",&l,&r)!=2)return 0;if(l>maxL)maxL=l;if(r<minR)minR=r;
 long long d=maxL-minR;printf("%lld\n", d<=0?0:(d+1)/2);}
return 0;}
