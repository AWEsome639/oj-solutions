#include <bits/stdc++.h>
using namespace std;
long long A[405];long long dp[405][405];
int main(){int N;scanf("%d",&N);int M=2*N;
 for(int i=0;i<M;i++)scanf("%lld",&A[i]);
 for(int i=0;i<=M;i++)for(int j=0;j<=M;j++)dp[i][j]=0;
 for(int len=2;len<=M;len+=2){
   for(int l=0;l+len-1<M;l++){
     int r=l+len-1;
     long long best=LLONG_MAX;
     best=dp[l+1][r-1]+llabs(A[l]-A[r]);
     for(int k=l+1;k<r;k+=2){ long long v=dp[l][k]+dp[k+1][r]; if(v<best)best=v; }
     dp[l][r]=best;
   }
 }
 printf("%lld\n",dp[0][M-1]);return 0;}
