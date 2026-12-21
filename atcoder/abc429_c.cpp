#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;scanf("%d",&N);vector<ll>cnt(N+1,0);for(int i=0;i<N;i++){int a;scanf("%d",&a);cnt[a]++;}ll ans=0;for(int v=1;v<=N;v++){ll c=cnt[v];if(c>=2)ans+=c*(c-1)/2*(N-c);}printf("%lld\n",ans);return 0;}
