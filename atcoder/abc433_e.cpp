#include <bits/stdc++.h>
using namespace std;
int X[200005],Y[200005];
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;
 while(T--){
  int N,M;scanf("%d %d",&N,&M);long long S=1LL*N*M;
  // S can be large? sum N*M <= 2e5 so fine as int
  int s=(int)S;for(int i=1;i<=N;i++)scanf("%d",&X[i]);for(int j=1;j<=M;j++)scanf("%d",&Y[j]);
  static int posX[200005],posY[200005]; // reuse arrays; only indices <= s matter
  for(int i=1;i<=s;i++){posX[i]=0;posY[i]=0;}
  bool ok=true;
  for(int i=1;i<=N;i++){int v=X[i];if(v<1||v>s||posX[v])ok=false;else posX[v]=i;}
  for(int j=1;j<=M;j++){int v=Y[j];if(v<1||v>s||posY[v])ok=false;else posY[v]=j;}
  if(ok){ // dominance check
    long long r=0,c=0;
    for(int v=s;v>=1;v--){ if(posX[v])r++; if(posY[v])c++; if((long long)(s-v+1)>r*c){ok=false;break;} }
  }
  if(!ok){out+="No\n";continue;}
  // construct
  vector<int> ans((size_t)N*M+1,0); // 1-indexed cell (i-1)*M+j
  int rowNM=posX[s], colNM=posY[s];
  for(int v=1;v<=s;v++){ if(posX[v]&&posY[v]) ans[(posX[v]-1)*M+posY[v]]=v; }
  for(int v=1;v<=s;v++){ if(posX[v]&&!posY[v]) ans[(posX[v]-1)*M+colNM]=v; }
  for(int v=1;v<=s;v++){ if(posY[v]&&!posX[v]) ans[(rowNM-1)*M+posY[v]]=v; }
  // remaining values
  vector<int> vals; vals.reserve(s);
  for(int v=s;v>=1;v--) if(!posX[v]&&!posY[v]) vals.push_back(v);
  // remaining cells with caps
  vector<pair<int,int>> cells; cells.reserve(vals.size());
  for(int i=1;i<=N;i++)for(int j=1;j<=M;j++){int idx=(i-1)*M+j; if(!ans[idx]){int cap=min(X[i],Y[j]); cells.push_back({cap,idx});}}
  sort(cells.rbegin(),cells.rend()); // descending by cap
  for(size_t k=0;k<vals.size();k++){ ans[cells[k].second]=vals[k]; }
  out+="Yes\n";
  for(int i=1;i<=N;i++){ for(int j=1;j<=M;j++){ out+=to_string(ans[(i-1)*M+j]); out+= (j==M?'\n':' '); } }
 }
 fwrite(out.data(),1,out.size(),stdout);return 0;}
