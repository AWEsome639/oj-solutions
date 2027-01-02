#include <bits/stdc++.h>
using namespace std;
int main(){long long a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;const long long M=1000000007;long long r=1;a%=M;
while(b>0){if(b&1)r=r*a%M;a=a*a%M;b>>=1;}
printf("%lld\n",r);return 0;}
