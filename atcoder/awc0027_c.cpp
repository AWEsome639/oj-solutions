#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<long long>x(N);for(int i=0;i<N;i++)scanf("%lld",&x[i]);sort(x.begin(),x.end());long long ans=0;for(int i=1;i<N;i++)ans=max(ans,x[i]-x[i-1]);printf("%lld\n",ans);return 0;}