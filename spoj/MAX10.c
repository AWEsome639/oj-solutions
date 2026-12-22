#include <stdio.h>
int main(){long long mx=-1,x;for(int i=0;i<10;i++){if(scanf("%lld",&x)!=1)break;if(x>mx)mx=x;}printf("Bilangan terbesar: %lld\n",mx);return 0;}
