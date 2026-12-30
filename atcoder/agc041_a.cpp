#include <cstdio>
#include <algorithm>
int main(){long long N,A,B;scanf("%lld %lld %lld",&N,&A,&B);long long d=B-A;if(d%2==0)printf("%lld\n",d/2);else printf("%lld\n",std::min(A-1,N-B)+1+(d-1)/2);return 0;}
