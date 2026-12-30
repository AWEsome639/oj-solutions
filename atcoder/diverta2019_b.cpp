#include <cstdio>
int main(){long long R,G,B,N;if(scanf("%lld %lld %lld %lld",&R,&G,&B,&N)!=4)return 0;long long c=0;for(long long r=0;r*R<=N;r++)for(long long g=0;r*R+g*G<=N;g++){long long rem=N-r*R-g*G;if(rem%B==0)c++;}printf("%lld\n",c);return 0;}
