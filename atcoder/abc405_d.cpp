#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;scanf("%d %d",&H,&W);vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 vector<string>T=S;queue<pair<int,int>>q;vector<vector<int>> dist(H,vector<int>(W,-1));
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)if(S[i][j]=='E'){dist[i][j]=0;q.push(make_pair(i,j));}
 int dr[4]={-1,1,0,0},dc[4]={0,0,-1,1};
 while(!q.empty()){pair<int,int> pr=q.front();q.pop();int i=pr.first,j=pr.second;for(int k=0;k<4;k++){int ni=i+dr[k],nj=j+dc[k];if(ni<0||ni>=H||nj<0||nj>=W)continue;if(S[ni][nj]!='.')continue;if(dist[ni][nj]!=-1)continue;dist[ni][nj]=dist[i][j]+1;
   char ar; if(k==0) ar='v'; else if(k==1) ar='^'; else if(k==2) ar='>'; else ar='<';
   T[ni][nj]=ar; q.push(make_pair(ni,nj));}}
 for(int i=0;i<H;i++) printf("%s\n",T[i].c_str());
 return 0;}
