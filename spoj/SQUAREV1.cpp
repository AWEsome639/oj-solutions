#include<bits/stdc++.h>
int main(){long long n;while(scanf("%lld",&n)==1){int r=0;for(long long a=0;2*a*a<=n;a++){long long x=n-a*a,b=sqrt(x);r+=b*b==x;}printf("%d\n",r);}}
