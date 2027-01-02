
#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<long long> s(N+1,0);
for(int i=1;i<=N;i++){long long a;scanf("%lld",&a);s[i]=s[i-1]+a;}
for(int i=0;i<Q;i++){int L,R;scanf("%d %d",&L,&R);printf("%lld\n",s[R]-s[L-1]);}
return 0;}
