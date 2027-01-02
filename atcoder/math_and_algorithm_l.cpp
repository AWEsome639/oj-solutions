#include <cstdio>
int main(){long long n;scanf("%lld",&n);if(n<2){printf("No\n");return 0;}int ok=1;for(long long i=2;i*i<=n;i++){if(n%i==0){ok=0;break;}}printf(ok?"Yes\n":"No\n");return 0;}
