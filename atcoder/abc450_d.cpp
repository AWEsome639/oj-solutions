#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll K;if(scanf("%d %lld",&N,&K)!=2)return 0;vector<ll>r(N);for(int i=0;i<N;i++){ll a;scanf("%lld",&a);r[i]=a%K;}sort(r.begin(),r.end());
 ll ans=r[N-1]-r[0];
 for(int t=1;t<N;t++){ll v=K+r[t-1]-r[t];if(v<ans)ans=v;}
 printf("%lld\n",ans);return 0;}
