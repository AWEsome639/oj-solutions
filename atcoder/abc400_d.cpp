#include <bits/stdc++.h>
using namespace std;
int main(){
 int H,W; scanf("%d %d",&H,&W);
 vector<string> S(H); for(int i=0;i<H;i++) cin>>S[i];
 int A,B,C,D; scanf("%d %d %d %d",&A,&B,&C,&D); --A;--B;--C;--D;
 const int INF=1e9; vector<int> dist(H*W,INF); deque<int> dq;
 int st=A*W+B; dist[st]=0; dq.push_back(st);
 int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
 while(!dq.empty()){ int u=dq.front(); dq.pop_front(); int r=u/W,c=u%W; int du=dist[u];
   for(int k=0;k<4;k++){ int nr=r+dr[k], nc=c+dc[k]; if(nr<0||nr>=H||nc<0||nc>=W) continue; if(S[nr][nc]!='.') continue; int v=nr*W+nc; if(dist[v]>du){ dist[v]=du; dq.push_front(v);} }
   for(int k=0;k<4;k++) for(int s=1;s<=2;s++){ int nr=r+dr[k]*s, nc=c+dc[k]*s; if(nr<0||nr>=H||nc<0||nc>=W) continue; int v=nr*W+nc; if(dist[v]>du+1){ dist[v]=du+1; dq.push_back(v);} }
 }
 printf("%d\n", dist[C*W+D]);
 return 0;
}
