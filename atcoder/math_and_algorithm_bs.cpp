#include <bits/stdc++.h>
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
long long d=(long long)sqrtl((long double)N);
while(d>1&&d*d>N)d--;
while((d+1)*(d+1)<=N)d++;
for(;d>=1;d--)if(N%d==0){printf("%lld\n",2*(d+N/d));return 0;}
return 0;}
