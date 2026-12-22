#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<ll>A(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);ll cur=1+A[1];for(int i=2;i<=N&&i<cur;i++){ll v=(ll)i+A[i];if(v>cur)cur=v;}ll ans=cur-1;if(ans>N)ans=N;printf("%lld\n",ans);return 0;}
