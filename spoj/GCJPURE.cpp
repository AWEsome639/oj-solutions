#include <bits/stdc++.h>
using namespace std;
const int MOD=100003, MAXN=500;
int C[MAXN+1][MAXN+1];
long long dp[MAXN+1][MAXN+1];
int ans[MAXN+1];
int main(){
  for(int i=0;i<=MAXN;i++){
    C[i][0]=C[i][i]=1;
    for(int j=1;j<i;j++) C[i][j]=(C[i-1][j]+C[i-1][j-1])%MOD;
  }
  for(int i=2;i<=MAXN;i++) dp[i][1]=1;
  for(int i=2;i<=MAXN;i++)
    for(int j=2;j<i;j++)
      for(int k=1;k<j;k++)
        if(i-j>=j-k){
          int N=i-j-1, K=j-k-1;
          if(K>=0 && N>=K) dp[i][j]=(dp[i][j]+dp[j][k]*C[N][K])%MOD;
        }
  for(int i=1;i<=MAXN;i++){long long s=0; for(int j=1;j<i;j++) s+=dp[i][j]; ans[i]=s%MOD;}
  int T; cin>>T;
  for(int t=1;t<=T;t++){int n;cin>>n; cout<<"Case #"<<t<<": "<<ans[n]<<"\n";}
}
