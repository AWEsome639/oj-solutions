#include <bits/stdc++.h>
using namespace std;
int N; long long M;
int A[20][20];
vector<long long> P[20], Q[20];
void dfs1(int i,int j,long long v){
  v=(v*10+A[i][j])%M;
  if(i+j==N-1){ P[i].push_back(v); return; }
  if(i+1<N) dfs1(i+1,j,v);
  if(j+1<N) dfs1(i,j+1,v);
}
void dfs2(int i,int j,long long v,long long mult){
  if(i+j==N-1){ Q[i].push_back(v); return; }
  v=(v+(long long)A[i][j]*mult)%M; mult=mult*10%M;
  if(i>0) dfs2(i-1,j,v,mult);
  if(j>0) dfs2(i,j-1,v,mult);
}
int main(){ if(scanf("%d %lld",&N,&M)!=2) return 0;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)scanf("%d",&A[i][j]);
  if(N==1){ printf("%d\n", (int)(A[0][0]%M)); return 0; }
  long long T=1; for(int k=0;k<N-1;k++) T=T*10%M;
  dfs1(0,0,0); dfs2(N-1,N-1,0,1);
  long long ans=0;
  for(int i=0;i<N;i++){ auto&q=Q[i]; sort(q.begin(),q.end());
    for(long long pv:P[i]){ long long r=pv*T%M; long long thr=M-1-r;
      auto it=upper_bound(q.begin(),q.end(),thr);
      if(it!=q.begin()){ --it; ans=max(ans, r+*it); }
      if(q.back()>thr) ans=max(ans, r+q.back()-M);
    }
  }
  printf("%lld\n", ans); return 0;
}
