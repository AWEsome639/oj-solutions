#include <bits/stdc++.h>
using namespace std;
int N;long long D,R;
int main(){scanf("%d %lld %lld",&N,&D,&R);
 vector<long long> H(N);for(int i=0;i<N;i++)scanf("%lld",&H[i]);
 // process by increasing height, segment tree over index for max dp
 vector<int> ord(N);for(int i=0;i<N;i++)ord[i]=i;
 sort(ord.begin(),ord.end(),[&](int x,int y){return H[x]<H[y];});
 int sz=1;while(sz<N)sz<<=1;
 vector<int> seg(2*sz,0);
 auto upd=[&](int p,int v){p+=sz;if(v<=seg[p])return;seg[p]=v;for(p>>=1;p;p>>=1)seg[p]=max(seg[2*p],seg[2*p+1]);};
 auto qry=[&](int l,int r){if(l<0)l=0;if(r>=N)r=N-1;int res=0;l+=sz;r+=sz+1;while(l<r){if(l&1)res=max(res,seg[l++]);if(r&1)res=max(res,seg[--r]);l>>=1;r>>=1;}return res;};
 vector<int> dp(N,0);
 int p=0;
 for(int t=0;t<N;t++){
   int i=ord[t];
   while(p<t&&H[ord[p]]<=H[i]-D){upd(ord[p],dp[ord[p]]+1);p++;}
   dp[i]=qry(i-(int)R,i+(int)R);
 }
 int ans=0;for(int i=0;i<N;i++)ans=max(ans,dp[i]);
 printf("%d\n",ans);return 0;}
