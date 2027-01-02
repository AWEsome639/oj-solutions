#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long H,W;if(scanf("%d %lld %lld",&N,&H,&W)!=3)return 0;long long x=0;
for(int i=0;i<N;i++){long long a,b;scanf("%lld %lld",&a,&b);x^=((a-1)^(b-1));}
printf("%s\n",x?"First":"Second");return 0;}
