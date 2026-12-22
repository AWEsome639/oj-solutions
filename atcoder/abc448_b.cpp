#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<ll>C(M+1),S(M+1,0);for(int j=1;j<=M;j++)scanf("%lld",&C[j]);for(int i=0;i<N;i++){int a;ll b;scanf("%d %lld",&a,&b);S[a]+=b;}ll ans=0;for(int j=1;j<=M;j++)ans+=min(C[j],S[j]);printf("%lld\n",ans);return 0;}
