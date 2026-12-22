#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;long long given=0;for(int i=0;i<N-1;i++){long long x;scanf("%lld",&x);given+=x;}long long total=(long long)N*(N+1)/2;printf("%lld\n",total-given);return 0;}
