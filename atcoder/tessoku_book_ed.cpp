#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; long long K;
  if(scanf("%d %lld",&N,&K)!=2) return 0;
  int LOG=1;
  while((1LL<<LOG)<=K) LOG++;
  LOG++;
  vector<int> base(N+1);
  for(int x=0;x<=N;x++){ int s=0,t=x; while(t){ s+=t%10; t/=10; } base[x]=x-s; }
  vector<vector<int>> up(LOG, vector<int>(N+1));
  for(int x=0;x<=N;x++) up[0][x]=base[x];
  for(int k=1;k<LOG;k++) for(int x=0;x<=N;x++) up[k][x]=up[k-1][up[k-1][x]];
  for(int i=1;i<=N;i++){
    int x=i;
    for(int k=0;k<LOG;k++) if((K>>k)&1) x=up[k][x];
    printf("%d\n",x);
  }
  return 0;
}
