#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long L,R;if(scanf("%d %lld %lld",&N,&L,&R)!=3)return 0;long long best=0,cur=0;for(int i=0;i<N;i++){long long t;scanf("%lld",&t);if(t>=L&&t<=R){cur++;if(cur>best)best=cur;}else cur=0;}printf("%lld\n",best);return 0;}