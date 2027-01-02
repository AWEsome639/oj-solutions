#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;long long ans=0;for(int i=0;i<N;i++){int A;scanf("%d",&A);for(int j=0;j<A;j++){int b;scanf("%d",&b);if(b>=K)ans++;}}printf("%lld\n",ans);return 0;}