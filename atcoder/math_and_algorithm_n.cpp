#include <cstdio>
int main(){long long n;scanf("%lld",&n);int first=1;for(long long p=2;p*p<=n;p++){while(n%p==0){printf(first?"%lld":" %lld",p);first=0;n/=p;}}if(n>1){printf(first?"%lld":" %lld",n);}printf("\n");return 0;}
