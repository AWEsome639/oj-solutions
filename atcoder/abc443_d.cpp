#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int N;scanf("%d",&N);vector<ll>R(N);for(int i=0;i<N;i++)scanf("%lld",&R[i]);vector<ll>x=R;
  for(int i=1;i<N;i++)if(x[i]>x[i-1]+1)x[i]=x[i-1]+1;
  for(int i=N-2;i>=0;i--)if(x[i]>x[i+1]+1)x[i]=x[i+1]+1;
  ll ans=0;for(int i=0;i<N;i++)ans+=R[i]-x[i];printf("%lld\n",ans);}return 0;}
