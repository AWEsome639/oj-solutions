#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N,K;scanf("%d %d",&N,&K);vector<long long> h(N);for(auto&x:h)scanf("%lld",&x);sort(h.begin(),h.end());long long ans=LLONG_MAX;for(int i=0;i+K-1<N;i++)ans=min(ans,h[i+K-1]-h[i]);printf("%lld\n",ans);}return 0;}
