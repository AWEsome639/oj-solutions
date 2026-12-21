#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];int N=H*W;
 vector<char> black(N,0);vector<int> cnt(N,0);
 int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};
 auto id=[&](int i,int j){return i*W+j;};
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){int u=id(i,j);if(S[i][j]=='#'){black[u]=1;for(int k=0;k<4;k++){int ni=i+dr[k],nj=j+dc[k];if(ni<0||ni>=H||nj<0||nj>=W)continue;cnt[id(ni,nj)]++;}}}
 vector<int> cur;for(int u=0;u<N;u++)if(!black[u]&&cnt[u]==1)cur.push_back(u);
 vector<int> mark(N,0);int stamp=0;
 while(!cur.empty()){
   for(int u:cur)black[u]=1;
   stamp++; vector<int> cand;
   for(int u:cur){int i=u/W,j=u%W;for(int k=0;k<4;k++){int ni=i+dr[k],nj=j+dc[k];if(ni<0||ni>=H||nj<0||nj>=W)continue;int v=id(ni,nj);if(black[v])continue;cnt[v]++;if(mark[v]!=stamp){mark[v]=stamp;cand.push_back(v);}}}
   vector<int> nxt;for(int v:cand)if(!black[v]&&cnt[v]==1)nxt.push_back(v);
   cur.swap(nxt);
 }
 int ans=0;for(int u=0;u<N;u++)ans+=black[u];printf("%d\n",ans);return 0;}
