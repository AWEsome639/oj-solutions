#include<cstdio>
int main(){int t;scanf("%d",&t);while(t--){long long n;scanf("%lld",&n);__int128 N=n,a=3*N*N*N+(2*N*N*N+9*N*N+2*N-(n&1))/4;printf("%llu\n",(unsigned long long)a);}return 0;}
