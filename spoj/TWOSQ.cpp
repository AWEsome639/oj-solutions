#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static bool is_square(ull x){ull r=sqrtl((long double)x);while((__uint128_t)r*r<x)r++;while((__uint128_t)r*r>x)r--;return r*r==x;}
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;if(N==0){printf("1\n");return 0;}ull n=(ull)N;ull R=1;bool bad=false;for(ull p=2;p*p<=n;p+=(p==2?1:2)){if(n%p==0){int e=0;while(n%p==0){n/=p;e++;}if(p%4==1)R*=e+1;else if(p%4==3&&(e&1))bad=true;}}if(n>1){if(n%4==1)R*=2;else if(n%4==3)bad=true;}if(bad){printf("0\n");return 0;}ull r2=4*R;ull a0=is_square((ull)N)?1:0;ull a2=((N%2==0)&&is_square((ull)N/2))?1:0;printf("%llu\n",(r2+4*a0+4*a2)/8);return 0;}
