#include <bits/stdc++.h>
using namespace std;
int main(){long long A,B;if(scanf("%lld %lld",&A,&B)!=2)return 0;
 long long g=std::gcd(A,B);
 __int128 v=(__int128)(A/g)*B;
 if(v>(__int128)1000000000000000000LL)printf("Large\n");
 else printf("%lld\n",(long long)v);return 0;}
