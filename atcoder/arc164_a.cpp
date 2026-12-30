#include <cstdio>
int main(){int T;if(scanf("%d",&T)!=1)return 0;
while(T--){long long n,k;scanf("%lld %lld",&n,&k);
 long long s=0,x=n; while(x>0){ s+=x%3; x/=3; }
 if(k>=s && k<=n && ((k-s)%2==0)) printf("Yes\n"); else printf("No\n"); }
return 0;}
