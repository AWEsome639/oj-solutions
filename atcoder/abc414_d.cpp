#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;scanf("%d %d",&N,&M);vector<ll>X(N);for(int i=0;i<N;i++)scanf("%lld",&X[i]);sort(X.begin(),X.end());
 vector<ll>g;g.reserve(N);for(int i=1;i<N;i++)g.push_back(X[i]-X[i-1]);sort(g.rbegin(),g.rend());
 ll ans=X[N-1]-X[0];for(int i=0;i<M-1&&i<(int)g.size();i++)ans-=g[i];
 printf("%lld\n",ans);return 0;}
