#include <bits/stdc++.h>
using namespace std;
int main(){int N,D;long long K;if(scanf("%d %d %lld",&N,&D,&K)!=3)return 0;long long need=D*K;long long ans=0;for(int i=0;i<N;i++){long long w;scanf("%lld",&w);if(w-need>=1)ans++;}printf("%lld\n",ans);return 0;}