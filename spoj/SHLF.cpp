#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=4000000000000000000LL;
int N; ll L;
vector<ll> H,W,prefW,mn,lz,dp;
void add(int node,int l,int r,int ql,int qr,ll v){if(ql<=l&&r<=qr){mn[node]+=v;lz[node]+=v;return;}ll z=lz[node];if(z){mn[node*2]+=z;lz[node*2]+=z;mn[node*2+1]+=z;lz[node*2+1]+=z;lz[node]=0;}int mid=(l+r)>>1;if(ql<=mid)add(node*2,l,mid,ql,qr,v);if(qr>mid)add(node*2+1,mid+1,r,ql,qr,v);mn[node]=min(mn[node*2],mn[node*2+1]);}
void setp(int node,int l,int r,int pos,ll val){if(l==r){mn[node]=val;lz[node]=0;return;}ll z=lz[node];if(z){mn[node*2]+=z;lz[node*2]+=z;mn[node*2+1]+=z;lz[node*2+1]+=z;lz[node]=0;}int mid=(l+r)>>1;if(pos<=mid)setp(node*2,l,mid,pos,val);else setp(node*2+1,mid+1,r,pos,val);mn[node]=min(mn[node*2],mn[node*2+1]);}
ll qmin(int node,int l,int r,int ql,int qr){if(ql<=l&&r<=qr)return mn[node];ll z=lz[node];if(z){mn[node*2]+=z;lz[node*2]+=z;mn[node*2+1]+=z;lz[node*2+1]+=z;lz[node]=0;}int mid=(l+r)>>1;ll res=INF;if(ql<=mid)res=qmin(node*2,l,mid,ql,qr);if(qr>mid)res=min(res,qmin(node*2+1,mid+1,r,ql,qr));return res;}
int main(){if(scanf("%d %lld",&N,&L)!=2)return 0;H.assign(N+1,0);W.assign(N+1,0);prefW.assign(N+1,0);for(int i=1;i<=N;i++){scanf("%lld %lld",&H[i],&W[i]);prefW[i]=prefW[i-1]+W[i];}mn.assign(4*(N+2),INF);lz.assign(4*(N+2),0);dp.assign(N+1,0);vector<array<ll,3>> st;int left=1;for(int i=1;i<=N;i++){ll h=H[i];int cur_l=i;while(!st.empty()&&st.back()[0]<=h){auto seg=st.back();st.pop_back();ll oh=seg[0];int l=seg[1],r=seg[2];if(h!=oh)add(1,0,N,l,r,h-oh);cur_l=l;}setp(1,0,N,i,dp[i-1]+h);st.push_back({h,cur_l,i});while(prefW[i]-prefW[left-1]>L)left++;dp[i]=qmin(1,0,N,left,i);}printf("%lld\n",dp[N]);return 0;}
