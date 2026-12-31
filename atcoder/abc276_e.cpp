#include <cstdio>
#include <vector>
#include <string>
#include <queue>
int main(){int h,w;if(scanf("%d %d",&h,&w)!=2)return 0;
std::vector<std::string> g(h);
for(int i=0;i<h;i++){char buf[1000005];scanf("%s",buf);g[i]=buf;}
int si=-1,sj=-1;
for(int i=0;i<h;i++)for(int j=0;j<w;j++)if(g[i][j]=='S'){si=i;sj=j;}
int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
std::vector<std::pair<int,int>> nb;
for(int d=0;d<4;d++){int ni=si+dx[d],nj=sj+dy[d];if(ni>=0&&ni<h&&nj>=0&&nj<w&&g[ni][nj]=='.')nb.push_back({ni,nj});}
int k=nb.size();
std::vector<int> dist(h*w,-1);
for(int t=0;t<k;t++){
  for(int i=0;i<h*w;i++)dist[i]=-1;
  std::queue<int> q;int s=nb[t].first*w+nb[t].second;
  dist[s]=0;q.push(s);
  while(!q.empty()){int cur=q.front();q.pop();int ci=cur/w,cj=cur%w;
    for(int d=0;d<4;d++){int ni=ci+dx[d],nj=cj+dy[d];
      if(ni<0||ni>=h||nj<0||nj>=w)continue;
      if(g[ni][nj]!='.')continue;
      int id=ni*w+nj;if(dist[id]!=-1)continue;
      dist[id]=dist[cur]+1;q.push(id);}}
  for(int u=0;u<k;u++){if(u==t)continue;int id=nb[u].first*w+nb[u].second;
    if(dist[id]>=2){printf("Yes\n");return 0;}}
}
printf("No\n");return 0;}
