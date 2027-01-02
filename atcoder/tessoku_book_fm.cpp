#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; long long K;
  if(scanf("%d %lld",&N,&K)!=2) return 0;
  vector<int> L(N),R(N);
  for(int i=0;i<N;i++) scanf("%d %d",&L[i],&R[i]);
  const int T=86400;
  vector<vector<int>> byR(T+1), byL(T+1);
  for(int i=0;i<N;i++){ if(R[i]<=T) byR[R[i]].push_back(i); if(L[i]<=T) byL[L[i]].push_back(i); }
  vector<int> F(T+2,0);
  for(int t=0;t<=T;t++){
    int best=(t>0?F[t-1]:0);
    for(size_t k=0;k<byR[t].size();k++){
      int i=byR[t][k];
      long long lim=(long long)L[i]-K;
      int base=0;
      if(lim>=0){ int tt=(int)(lim>T?T:lim); base=F[tt]; }
      int v=base+1;
      if(v>best) best=v;
    }
    F[t]=best;
  }
  vector<int> G(T+2,0);
  for(int t=T;t>=0;t--){
    int best=G[t+1];
    for(size_t k=0;k<byL[t].size();k++){
      int i=byL[t][k];
      long long lim=(long long)R[i]+K;
      int base=0;
      if(lim<=T){ base=G[(int)lim]; }
      int v=base+1;
      if(v>best) best=v;
    }
    G[t]=best;
  }
  for(int i=0;i<N;i++){
    long long a=(long long)L[i]-K;
    int fa=0; if(a>=0){ int tt=(int)(a>T?T:a); fa=F[tt]; }
    long long bb=(long long)R[i]+K;
    int gb=0; if(bb<=T){ gb=G[(int)bb]; }
    printf("%d\n",1+fa+gb);
  }
  return 0;
}
