#include <bits/stdc++.h>
using namespace std;
const int MOD=2017;
struct Mat{ int n; vector<vector<int>> a; Mat(int n):n(n),a(n,vector<int>(n,0)){} };
Mat mul(const Mat&A,const Mat&B){
  Mat C(A.n);
  for(int i=0;i<A.n;i++) for(int k=0;k<A.n;k++) if(A.a[i][k]){
    int x=A.a[i][k];
    for(int j=0;j<A.n;j++) C.a[i][j]=(C.a[i][j]+x*B.a[k][j])%MOD;
  }
  return C;
}
int main(){
  int N,M; cin>>N>>M;
  Mat A(N+1);
  A.a[0][0]=1;
  for(int i=0;i<M;i++){int u,v;cin>>u>>v;A.a[u][v]=1;A.a[v][u]=1;}
  for(int i=1;i<=N;i++){A.a[i][i]=1;A.a[i][0]=1;}
  int t; cin>>t;
  Mat R(N+1); for(int i=0;i<=N;i++) R.a[i][i]=1;
  long long e=t;
  while(e){ if(e&1) R=mul(R,A); A=mul(A,A); e>>=1; }
  long long ans=0;
  for(int j=0;j<=N;j++) ans=(ans+R.a[1][j])%MOD;
  cout<<ans<<"\n";
}
// Time: O(N^3 log t), Memory: O(N^2)
