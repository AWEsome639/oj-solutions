#include <cstdio>
#include <cstring>
#include <iostream>
#include <queue>
#include <string>
using namespace std;
int main(){string a,b;int dx[8]={-2,-2,-1,-1,1,1,2,2},dy[8]={-1,1,-2,2,-2,2,-1,1};while(cin>>a>>b){int sx=a[0]-'a',sy=a[1]-'1',tx=b[0]-'a',ty=b[1]-'1';int dist[8][8];memset(dist,-1,sizeof(dist));queue<int> q;q.push(sx*8+sy);dist[sx][sy]=0;while(!q.empty()){int cur=q.front();q.pop();int x=cur/8,y=cur%8;for(int k=0;k<8;k++){int nx=x+dx[k],ny=y+dy[k];if(nx>=0&&nx<8&&ny>=0&&ny<8&&dist[nx][ny]==-1){dist[nx][ny]=dist[x][y]+1;q.push(nx*8+ny);}}}cout<<"To get from "<<a<<" to "<<b<<" takes "<<dist[tx][ty]<<" knight moves."<<endl;}return 0;}
