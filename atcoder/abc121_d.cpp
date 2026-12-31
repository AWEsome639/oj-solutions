#include <cstdio>
long long g(long long n){if(n<0)return 0;long long r=n%4;if(r==0)return n;if(r==1)return 1;if(r==2)return n+1;return 0;}
int main(){long long A,B;if(scanf("%lld %lld",&A,&B)!=2)return 0;printf("%lld\n",g(B)^g(A-1));return 0;}