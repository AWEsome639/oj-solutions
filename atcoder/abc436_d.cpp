#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];int N=H*W;
 vector<vector<int>> pos(26);for(int i=0;i<H;i++)for(int j=0;j<W;j++){char c=S[i][j];if(c>='a'&&c<='z')pos[c-'a'].push_back(i*W+j);}
 vector<int> dist(N,-1);vector<char> used(26,0);deque<int> q;dist[0]=0;q.push_back(0);
 const int dr[4]={1,-1,0,0},dc[4]={0,0,1,-1};
 while(!q.empty()){int u=q.front();q.pop_front();int i=u/W,j=u%W;int d=dist[u];
   for(int k=0;k<4;k++){int ni=i+dr[k],nj=j+dc[k];if(ni<0||ni>=H||nj<0||nj>=W)continue;if(S[ni][nj]=='#')continue;int v=ni*W+nj;if(dist[v]==-1){dist[v]=d+1;q.push_back(v);}}
   char c=S[i][j];if(c>='a'&&c<='z'&&!used[c-'a']){used[c-'a']=1;for(size_t k=0;k<pos[c-'a'].size();k++){int v=pos[c-'a'][k];if(dist[v]==-1){dist[v]=d+1;q.push_back(v);}}}
 }
 printf("%d\n",dist[N-1]);return 0;}
