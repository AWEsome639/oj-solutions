#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;
 const int dr[4]={0,1,0,-1}, dc[4]={1,0,-1,0};
 while(T--){int H,W;scanf("%d %d",&H,&W);vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
  int V=H*W*4;vector<int> dist(V,1e9);deque<int> dq;vector<char> done(V,0);
  int start=0*4+0; // cell(0,0), dir right
  dist[start]=0;dq.push_front(start);int ans=1e9;
  auto refl=[](int t,int d)->int{ if(t==0)return d; if(t==1)return d^1; return 3-d; };
  while(!dq.empty()){int s=dq.front();dq.pop_front();if(done[s])continue;done[s]=1;int dd=dist[s];if(dd>=ans)continue;
    int cell=s/4,d=s%4;int i=cell/W,j=cell%W;int cur=S[i][j]-'A';
    for(int t=0;t<3;t++){int nd=refl(t,d);int cost=(t!=cur)?1:0;int ni=i+dr[nd],nj=j+dc[nd];
      if(ni<0||ni>=H||nj<0||nj>=W){ if(i==H-1&&j==W-1&&nd==0){ if(dd+cost<ans)ans=dd+cost; } continue; }
      int ns=(ni*W+nj)*4+nd;int ndist=dd+cost;if(ndist<dist[ns]){dist[ns]=ndist;if(cost==0)dq.push_front(ns);else dq.push_back(ns);} }
  }
  char buf[16];snprintf(buf,16,"%d\n",ans);out+=buf;
 }
 fwrite(out.data(),1,out.size(),stdout);return 0;}
