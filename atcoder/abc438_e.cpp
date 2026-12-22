#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<int> f(N+1);for(int i=1;i<=N;i++)scanf("%d",&f[i]);
 vector<int> indeg(N+1,0);for(int i=1;i<=N;i++)indeg[f[i]]++;
 queue<int> qu;for(int i=1;i<=N;i++)if(indeg[i]==0)qu.push(i);
 vector<int> ord;ord.reserve(N);
 while(!qu.empty()){int v=qu.front();qu.pop();ord.push_back(v);int u=f[v];if(--indeg[u]==0)qu.push(u);}
 vector<int> cid(N+1,-1),pos(N+1,-1),depth(N+1,0),entry(N+1,0);
 vector<ll> pathSum(N+1,0);
 vector<vector<ll>> cpref;vector<ll> ctot;int nc=0;
 for(int v=1;v<=N;v++)if(indeg[v]>0&&cid[v]==-1){
   vector<int> cyc;int u=v;do{cyc.push_back(u);u=f[u];}while(u!=v);
   int L=cyc.size();vector<ll> pref(L+1,0);
   for(int k=0;k<L;k++){cid[cyc[k]]=nc;pos[cyc[k]]=k;entry[cyc[k]]=cyc[k];pref[k+1]=pref[k]+cyc[k];}
   cpref.push_back(pref);ctot.push_back(pref[L]);nc++;
 }
 for(int idx=(int)ord.size()-1;idx>=0;idx--){int v=ord[idx];int u=f[v];depth[v]=depth[u]+1;pathSum[v]=v+pathSum[u];entry[v]=entry[u];}
 int LOG=1;while((1<<LOG)<=N)LOG++;
 vector<vector<int>> up(LOG,vector<int>(N+1));
 for(int v=1;v<=N;v++)up[0][v]=f[v];
 for(int k=1;k<LOG;k++)for(int v=1;v<=N;v++)up[k][v]=up[k-1][up[k-1][v]];
 string out;out.reserve((size_t)Q*16);
 for(int qi=0;qi<Q;qi++){ll T;int b;scanf("%lld %d",&T,&b);ll ans=0;
   if(T<=depth[b]){int anc=b;ll tt=T;int k=0;while(tt){if(tt&1)anc=up[k][anc];tt>>=1;k++;}ans=pathSum[b]-pathSum[anc];}
   else{ans=pathSum[b];ll rem=T-depth[b];int e=entry[b];int c=cid[e];int L=(int)cpref[c].size()-1;ll total=ctot[c];
     ans+=(rem/L)*total;int r=(int)(rem%L);int p=pos[e];ll cp;
     if(p+r<=L)cp=cpref[c][p+r]-cpref[c][p];else cp=(cpref[c][L]-cpref[c][p])+cpref[c][p+r-L];
     ans+=cp;}
   out+=to_string(ans);out+='\n';
 }
 fwrite(out.data(),1,out.size(),stdout);return 0;}
