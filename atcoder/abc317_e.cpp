#include <cstdio>
#include <vector>
#include <string>
#include <queue>
int main(){int h,w;if(scanf("%d %d",&h,&w)!=2)return 0;
std::vector<std::string> g(h);
for(int i=0;i<h;i++){char buf[2005];scanf("%s",buf);g[i]=buf;}
std::vector<std::vector<char>> bad(h,std::vector<char>(w,0));
auto block=[&](int i,int j){if(g[i][j]=='.'||g[i][j]=='S'||g[i][j]=='G')bad[i][j]=1;};
for(int i=0;i<h;i++)for(int j=0;j<w;j++){
  char c=g[i][j];
  if(c=='<'){for(int k=j-1;k>=0;k--){if(g[i][k]=='.'||g[i][k]=='S'||g[i][k]=='G')block(i,k);else break;}}
  else if(c=='>'){for(int k=j+1;k<w;k++){if(g[i][k]=='.'||g[i][k]=='S'||g[i][k]=='G')block(i,k);else break;}}
  else if(c=='^'){for(int k=i-1;k>=0;k--){if(g[k][j]=='.'||g[k][j]=='S'||g[k][j]=='G')block(k,j);else break;}}
  else if(c=='v'){for(int k=i+1;k<h;k++){if(g[k][j]=='.'||g[k][j]=='S'||g[k][j]=='G')block(k,j);else break;}}
}
int si=-1,sj=-1,gi=-1,gj=-1;
for(int i=0;i<h;i++)for(int j=0;j<w;j++){if(g[i][j]=='S'){si=i;sj=j;}if(g[i][j]=='G'){gi=i;gj=j;}}
std::vector<int> dist(h*w,-1);
std::queue<int> q;int s=si*w+sj;dist[s]=0;q.push(s);
int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
while(!q.empty()){int cur=q.front();q.pop();int ci=cur/w,cj=cur%w;
  for(int d=0;d<4;d++){int ni=ci+dx[d],nj=cj+dy[d];
    if(ni<0||ni>=h||nj<0||nj>=w)continue;
    char c=g[ni][nj];
    if(c!='.'&&c!='G')continue;
    if(bad[ni][nj])continue;
    int id=ni*w+nj;if(dist[id]!=-1)continue;
    dist[id]=dist[cur]+1;q.push(id);}}
printf("%d\n",dist[gi*w+gj]);return 0;}
