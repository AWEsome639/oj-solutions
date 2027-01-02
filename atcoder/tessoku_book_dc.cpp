#include <bits/stdc++.h>
using namespace std;
int main(){long long H,W;if(scanf("%lld %lld",&H,&W)!=2)return 0;const long long M=1000000007;
long long n=H+W-2,k=min(H-1,W-1);long long num=1,den=1;
for(long long i=1;i<=k;i++){num=num%M*((n-k+i)%M)%M;den=den*i%M;}
long long e=M-2,inv=1,p=den%M;while(e){if(e&1)inv=inv*p%M;p=p*p%M;e>>=1;}
printf("%lld\n",num*inv%M);return 0;}
