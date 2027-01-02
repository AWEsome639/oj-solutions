#include <bits/stdc++.h>
using namespace std;
int main(){
  int N,M; long long K;
  if(scanf("%d %d %lld",&N,&M,&K)!=3) return 0;
  vector<int> A(M),B(M); vector<long long> S(M),T(M);
  for(int i=0;i<M;i++) scanf("%d %lld %d %lld",&A[i],&S[i],&B[i],&T[i]);
  vector<int> byT(M), byS(M);
  for(int i=0;i<M;i++){ byT[i]=i; byS[i]=i; }
  sort(byT.begin(),byT.end(),[&](int x,int y){ return T[x]<T[y]; });
  sort(byS.begin(),byS.end(),[&](int x,int y){ return S[x]<S[y]; });
  vector<int> dp(M,0), best(N+1,0);
  int ptr=0;
  for(int qi=0;qi<M;qi++){
    int j=byS[qi];
    while(ptr<M && T[byT[ptr]]+K<=S[j]){
      int i=byT[ptr];
      if(dp[i]>best[B[i]]) best[B[i]]=dp[i];
      ptr++;
    }
    dp[j]=1+best[A[j]];
  }
  int ans=0;
  for(int i=0;i<M;i++) if(dp[i]>ans) ans=dp[i];
  printf("%d\n",ans);
  return 0;
}
