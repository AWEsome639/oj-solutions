#include<cstdio>
int main(){int T;scanf("%d",&T);while(T--){long long A,N,d,m;scanf("%lld",&A);N=A*A+1;for(d=A;N%d;d--);m=d+N/d;printf("%lld\n",2*A+m);}}
