#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 vector<string> g(N);
 for(int i=0;i<N;i++) cin>>g[i];
 int sr=-1,sc=-1,gr=-1,gc=-1;
 for(int i=0;i<N;i++) for(int j=0;j<N;j++){ if(g[i][j]=='S'){sr=i;sc=j;} if(g[i][j]=='G'){gr=i;gc=j;} }
 vector<vector<int>> d(N, vector<int>(N,-1));
 queue<pair<int,int>> q; d[sr][sc]=0; q.push({sr,sc});
 int dr[4]={1,-1,0,0}, dc[4]={0,0,1,-1};
 while(!q.empty()){ auto pr=q.front(); q.pop(); int r=pr.first,c=pr.second;
   for(int k=0;k<4;k++){ int nr=r+dr[k], nc=c+dc[k];
     if(nr<0||nr>=N||nc<0||nc>=N) continue;
     if(g[nr][nc]=='#') continue;
     if(d[nr][nc]<0){ d[nr][nc]=d[r][c]+1; q.push({nr,nc}); }
   }
 }
 cout<<d[gr][gc]+1<<"\n"; return 0;}
