#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int H,W,Q; if(!(cin>>H>>W>>Q)) return 0;
 vector<char> g((size_t)H*W);
 for(int i=0;i<H;i++){ string s; cin>>s; for(int j=0;j<W;j++) g[(size_t)i*W+j]=s[j]; }
 vector<char> done((size_t)H*W,0);
 long long cnt=0;
 int dr[4]={1,-1,0,0}, dc[4]={0,0,1,-1};
 for(int i=0;i<H;i++) for(int j=0;j<W;j++){
   if(g[(size_t)i*W+j]!='B') continue;
   bool f=false;
   for(int k=0;k<4;k++){ int ni=i+dr[k], nj=j+dc[k];
     if(ni<0||ni>=H||nj<0||nj>=W) continue;
     if(g[(size_t)ni*W+nj]=='R'){ f=true; break; } }
   if(f){ done[(size_t)i*W+j]=1; cnt++; }
 }
 for(int q=0;q<Q;q++){
   int u,d,l,r; cin>>u>>d>>l>>r; u--; d--; l--; r--;
   vector<pair<int,int>> cells;
   for(int i=u;i<=d;i++){ cells.push_back({i,l}); if(r!=l) cells.push_back({i,r}); }
   for(int j=l;j<=r;j++){ cells.push_back({u,j}); if(d!=u) cells.push_back({d,j}); }
   for(size_t t=0;t<cells.size();t++){
     int i=cells[t].first, j=cells[t].second;
     size_t idx=(size_t)i*W+j;
     if(g[idx]!='E') continue;
     g[idx]='R';
     for(int k=0;k<4;k++){ int ni=i+dr[k], nj=j+dc[k];
       if(ni<0||ni>=H||nj<0||nj>=W) continue;
       size_t id2=(size_t)ni*W+nj;
       if(g[id2]=='B' && !done[id2]){ done[id2]=1; cnt++; }
     }
   }
   cout<<cnt<<"\n";
 }
 return 0;}
