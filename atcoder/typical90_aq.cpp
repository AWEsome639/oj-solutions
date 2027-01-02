#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;scanf("%d %d",&H,&W);int rs,cs,rt,ct;scanf("%d %d %d %d",&rs,&cs,&rt,&ct);rs--;cs--;rt--;ct--;
 vector<string> S(H);for(int i=0;i<H;i++){char buf[1005];scanf("%s",buf);S[i]=buf;}
 int n=H*W;const int INF=1e9;
 vector<array<int,4>> d(n);for(int i=0;i<n;i++)for(int k=0;k<4;k++)d[i][k]=INF;
 // 0:down 1:up 2:right 3:left
 int ddr[4]={1,-1,0,0},ddc[4]={0,0,1,-1};
 deque<pair<int,int>> dq;
 int s=rs*W+cs;
 for(int k=0;k<4;k++){d[s][k]=0;dq.push_back({s,k});}
 while(!dq.empty()){auto [v,k]=dq.front();dq.pop_front();int r=v/W,c=v%W;
  int nr=r+ddr[k],nc=c+ddc[k];if(nr<0||nr>=H||nc<0||nc>=W)continue;if(S[nr][nc]=='#')continue;
  int u=nr*W+nc;if(d[v][k]<d[u][k]){d[u][k]=d[v][k];dq.push_front({u,k});}
  for(int k2=0;k2<4;k2++){if(k2==k)continue;if(d[v][k]+1<d[u][k2]){d[u][k2]=d[v][k]+1;dq.push_back({u,k2});}}
 }
 int t=rt*W+ct;int ans=INF;for(int k=0;k<4;k++)ans=min(ans,d[t][k]);
 printf("%d\n",ans);return 0;}
