#include <cstdio>
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){long long n;scanf("%lld",&n);
if(n%2==1)printf("Odd\n");else if(n%4==2)printf("Same\n");else printf("Even\n");}return 0;}
