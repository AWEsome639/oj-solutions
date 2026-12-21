#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int H,W;scanf("%d %d",&H,&W);vector<vector<ll>> A(H,vector<ll>(W));for(int i=0;i<H;i++)for(int j=0;j<W;j++)scanf("%lld",&A[i][j]);
 int D=H+W-1;vector<ll> P(D);ll sumP=0;for(int k=0;k<D;k++){scanf("%lld",&P[k]);sumP+=P[k];}
 auto feasible=[&](ll x)->bool{vector<ll> dp((size_t)H*W,-1);for(int i=0;i<H;i++)for(int j=0;j<W;j++){ll prev=-1;if(i==0&&j==0)prev=x;else{if(i>0)prev=max(prev,dp[(size_t)(i-1)*W+j]);if(j>0)prev=max(prev,dp[(size_t)i*W+j-1]);}if(prev<0)continue;ll coins=prev+A[i][j];ll need=P[i+j];if(coins>=need)dp[(size_t)i*W+j]=coins-need;}return dp[(size_t)(H-1)*W+(W-1)]>=0;};
 ll lo=-1,hi=sumP;while(hi-lo>1){ll mid=lo+(hi-lo)/2;if(feasible(mid))hi=mid;else lo=mid;}
 printf("%lld\n",hi);return 0;}
