#include <cstdio>
long long L(long long y){if(y<0)return 0;return y/4-y/100+y/400;}
int main(){long long A,B;if(scanf("%lld %lld",&A,&B)!=2)return 0;printf("%lld\n",L(B)-L(A-1));return 0;}
