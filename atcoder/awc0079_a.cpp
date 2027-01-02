#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;
if(!(cin>>N>>M)) return 0;
vector<string> g(N);
for(int i=0;i<N;i++) cin>>g[i];
bool ok=true;
for(int i=0;i<N && ok;i++) for(int j=0;j<M;j++){
  if(g[i][j]!='#') continue;
  int c=0;
  if(i>0 && g[i-1][j]=='#') c++;
  if(i+1<N && g[i+1][j]=='#') c++;
  if(j>0 && g[i][j-1]=='#') c++;
  if(j+1<M && g[i][j+1]=='#') c++;
  if(c<1||c>3){ ok=false; break; }
}
cout<<(ok?"Yes":"No")<<'\n';
return 0;}
