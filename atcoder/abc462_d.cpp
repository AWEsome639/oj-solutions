#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll D;if(scanf("%d %lld",&N,&D)!=2)return 0;vector<pair<int,int>> seg(N);int mxT=0;for(int i=0;i<N;i++){int s,t;scanf("%d %d",&s,&t);seg[i]=make_pair(s,t);if(t>mxT)mxT=t;}
 sort(seg.begin(),seg.end());
 vector<ll> bitC(mxT+2,0),bitS(mxT+2,0);
 auto add=[&](int idx,ll c,ll s){for(int i=idx;i<=mxT+1;i+=i&-i){bitC[i]+=c;bitS[i]+=s;}};
 auto qryC=[&](int idx){ll r=0;int i=idx;while(i>0){r+=bitC[i];i-=i&-i;}return r;};
 auto qryS=[&](int idx){ll r=0;int i=idx;while(i>0){r+=bitS[i];i-=i&-i;}return r;};
 ll ans=0;ll totPrev=0;
 for(int k=0;k<N;k++){int S=seg[k].first,T=seg[k].second;
   ll thr=(ll)S+D-1;
   if(thr<T){ll c1=qryC(T)-qryC((int)thr);ll s1=qryS(T)-qryS((int)thr);ans+=s1-c1*thr;}
   ll cnt2=totPrev-qryC(T);
   ll L=(ll)T-S-D+1;if(L>0&&cnt2>0)ans+=cnt2*L;
   add(T,1,T);totPrev++;
 }
 printf("%lld\n",ans);return 0;}
