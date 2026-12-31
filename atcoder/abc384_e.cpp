#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;long long X;
scanf("%d %d %lld",&H,&W,&X);int P,Q;scanf("%d %d",&P,&Q);--P;--Q;
vector<vector<long long>> A(H,vector<long long>(W));
for(int i=0;i<H;i++)for(int j=0;j<W;j++)scanf("%lld",&A[i][j]);
vector<vector<char>> vis(H,vector<char>(W,0));
typedef tuple<long long,int,int> T;
priority_queue<T,vector<T>,greater<T>> pq;
long long cur=A[P][Q];vis[P][Q]=1;
int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
for(int d=0;d<4;d++){int nx=P+dx[d],ny=Q+dy[d];if(nx>=0&&nx<H&&ny>=0&&ny<W&&!vis[nx][ny]){vis[nx][ny]=1;pq.push(T(A[nx][ny],nx,ny));}}
while(!pq.empty()){
 long long v;int x,y;tie(v,x,y)=pq.top();
 if((__int128)v*(__int128)X>=cur)break;
 pq.pop();
 cur+=v;
 for(int d=0;d<4;d++){int nx=x+dx[d],ny=y+dy[d];if(nx>=0&&nx<H&&ny>=0&&ny<W&&!vis[nx][ny]){vis[nx][ny]=1;pq.push(T(A[nx][ny],nx,ny));}}
}
printf("%lld\n",cur);return 0;}
