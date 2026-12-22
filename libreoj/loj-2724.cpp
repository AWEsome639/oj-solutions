#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int>P(M);for(int i=0;i<M;i++)scanf("%d",&P[i]);
 vector<ll> diff(N+2,0);
 for(int j=0;j+1<M;j++){int a=P[j],b=P[j+1];if(a>b)swap(a,b); // edges a..b-1
   diff[a]++;diff[b]--;}
 ll ans=0;ll cur=0;
 for(int i=1;i<=N-1;i++){cur+=diff[i];ll A,B,C;scanf("%lld %lld %lld",&A,&B,&C);ll c1=cur*A;ll c2=cur*B+C;ans+=min(c1,c2);}
 printf("%lld\n",ans);return 0;}
