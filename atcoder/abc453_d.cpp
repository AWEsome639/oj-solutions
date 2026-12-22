#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 int si=-1,sj=-1;for(int i=0;i<H;i++)for(int j=0;j<W;j++)if(S[i][j]=='S'){si=i;sj=j;}
 const int di[4]={-1,1,0,0},dj[4]={0,0,-1,1};const char dc[4]={'U','D','L','R'};
 size_t tot=(size_t)H*W*4;vector<int> par(tot,-2);vector<int> q;q.reserve(tot);
 int goal=-1;
 for(int d=0;d<4&&goal<0;d++){int ni=si+di[d],nj=sj+dj[d];if(ni<0||ni>=H||nj<0||nj>=W)continue;if(S[ni][nj]=='#')continue;int id=(int)(((size_t)(ni*W+nj)<<2)|d);if(par[id]==-2){par[id]=-1;q.push_back(id);if(S[ni][nj]=='G'){goal=id;break;}}}
 for(size_t head=0;head<q.size()&&goal<0;head++){int id=q[head];int d=id&3;int cell=id>>2;int i=cell/W,j=cell%W;char ch=S[i][j];
  for(int nd=0;nd<4;nd++){if(ch=='o'&&nd!=d)continue;if(ch=='x'&&nd==d)continue;int ni=i+di[nd],nj=j+dj[nd];if(ni<0||ni>=H||nj<0||nj>=W)continue;if(S[ni][nj]=='#')continue;int nid=(int)(((size_t)(ni*W+nj)<<2)|nd);if(par[nid]==-2){par[nid]=id;q.push_back(nid);if(S[ni][nj]=='G'){goal=nid;break;}}}
 }
 if(goal<0){puts("No");return 0;}
 string path;int cur=goal;while(cur!=-1){path+=dc[cur&3];cur=par[cur];}reverse(path.begin(),path.end());
 puts("Yes");puts(path.c_str());return 0;}
