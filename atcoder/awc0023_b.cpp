#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;long long cur=0;for(int i=1;i<=N;i++){long long a;scanf("%lld",&a);cur+=a;if(i<N){long long b;scanf("%lld",&b);if(b>=cur)cur=0;else cur-=b;}}printf("%lld\n",cur);return 0;}