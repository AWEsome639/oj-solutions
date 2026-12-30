#include <cstdio>
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){long long L,R;if(scanf("%lld %lld",&L,&R)!=2)return 0;long long n=R-L+1;if(L>R-L){puts("0");continue;}long long hi=R-L-L+1, lo=1;printf("%lld\n", hi*(hi+1)/2);}
 return 0;}
