#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long S;scanf("%d %lld",&N,&S);
 vector<long long> A(N),B(N);
 for(int i=0;i<N;i++)scanf("%lld %lld",&A[i],&B[i]);
 vector<vector<char>> dp(N+1,vector<char>(S+1,0));
 dp[0][0]=1;
 for(int i=0;i<N;i++)for(long long s=0;s<=S;s++){ if(!dp[i][s])continue;
   if(s+A[i]<=S)dp[i+1][s+A[i]]=1;
   if(s+B[i]<=S)dp[i+1][s+B[i]]=1;}
 if(!dp[N][S]){printf("Impossible\n");return 0;}
 string res(N,'?');long long s=S;
 for(int i=N-1;i>=0;i--){ if(s-A[i]>=0&&dp[i][s-A[i]]){res[i]='A';s-=A[i];}else{res[i]='B';s-=B[i];} }
 printf("%s\n",res.c_str());return 0;}
