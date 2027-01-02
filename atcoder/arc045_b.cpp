#include <bits/stdc++.h>
using namespace std;
int main(){ int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
  vector<int> diff(N+2,0);
  vector<int> s(M), t(M);
  for(int i=0;i<M;i++){ scanf("%d %d",&s[i],&t[i]); diff[s[i]-1]++; diff[t[i]]--; }
  vector<int> cnt(N,0); int cur=0;
  for(int i=0;i<N;i++){ cur+=diff[i]; cnt[i]=cur; }
  int LG=1; while((1<<LG)<=N) LG++;
  vector<vector<int>> st(LG, vector<int>(N));
  st[0]=cnt;
  for(int k=1;k<LG;k++) for(int i=0;i+(1<<k)<=N;i++) st[k][i]=min(st[k-1][i], st[k-1][i+(1<<(k-1))]);
  auto qmin=[&](int l,int r)->int{ int k=0; while((1<<(k+1))<=r-l+1) k++; return min(st[k][l], st[k][r-(1<<k)+1]); };
  vector<int> out;
  for(int i=0;i<M;i++){ if(qmin(s[i]-1,t[i]-1)>=2) out.push_back(i+1); }
  printf("%d\n",(int)out.size());
  for(int v: out) printf("%d\n",v);
  return 0; }
