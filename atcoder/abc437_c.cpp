#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int N;scanf("%d",&N);vector<ll>C(N);ll SP=0;for(int i=0;i<N;i++){ll w,p;scanf("%lld %lld",&w,&p);C[i]=w+p;SP+=p;}sort(C.begin(),C.end());ll s=0;int cnt=0;for(int i=0;i<N;i++){if(s+C[i]<=SP){s+=C[i];cnt++;}else break;}printf("%d\n",cnt);}return 0;}
