#include <bits/stdc++.h>
using namespace std;
int main(){ int H,W; if(!(cin>>H)) return 0; cin>>W; vector<string> g(H); for(auto&s:g) cin>>s;
  int si=-1,sj=-1,gi=-1,gj=-1;
  for(int i=0;i<H;i++) for(int j=0;j<W;j++){ if(g[i][j]=='s'){si=i;sj=j;} if(g[i][j]=='g'){gi=i;gj=j;} }
  const int INF=1e9;
  vector<vector<int>> d(H, vector<int>(W, INF));
  deque<int> dq; d[si][sj]=0; dq.push_front(si*W+sj);
  int di[4]={1,-1,0,0}, dj[4]={0,0,1,-1};
  while(!dq.empty()){
    int id=dq.front(); dq.pop_front();
    int i=id/W, j=id%W; int cd=d[i][j];
    for(int k=0;k<4;k++){
      int ni=i+di[k], nj=j+dj[k];
      if(ni<0||ni>=H||nj<0||nj>=W) continue;
      int w=(g[ni][nj]=='#')?1:0;
      if(cd+w<d[ni][nj]){ d[ni][nj]=cd+w; if(w==0) dq.push_front(ni*W+nj); else dq.push_back(ni*W+nj); }
    }
  }
  cout<<(d[gi][gj]<=2?"YES":"NO")<<endl;
  return 0; }
