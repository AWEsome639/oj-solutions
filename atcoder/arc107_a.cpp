#include <cstdio>
const long long M=998244353;
int main(){long long a,b,c;if(scanf("%lld %lld %lld",&a,&b,&c)!=3)return 0;
long long sa=a%M*(a%M)%M*((M+1)/2)%M; /* a(a+1)/2 mod */
long long A=((a%M)*((a+1)%M)%M)*((M+1)/2)%M;
long long B=((b%M)*((b+1)%M)%M)*((M+1)/2)%M;
long long C=((c%M)*((c+1)%M)%M)*((M+1)/2)%M;
printf("%lld\n",A*B%M*C%M);return 0;}
