#include <bits/stdc++.h>
using namespace std;
int main(){int N,S;if(scanf("%d %d",&N,&S)!=2)return 0;vector<int>A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);
vector<vector<unsigned char>>dp(N+1,vector<unsigned char>(S+1,0));
vector<vector<unsigned char>>pk(N+1,vector<unsigned char>(S+1,0));
dp[0][0]=1;
for(int i=0;i<N;i++)for(int s=0;s<=S;s++){if(!dp[i][s])continue;dp[i+1][s]=1;pk[i+1][s]=0;long long t=(long long)s+A[i];if(t<=S&&!dp[i+1][(int)t]){dp[i+1][(int)t]=1;pk[i+1][(int)t]=1;}}
if(!dp[N][S]){printf("-1\n");return 0;}
vector<int>res;int s=S;for(int i=N;i>=1;i--){if(pk[i][s]){res.push_back(i);s-=A[i-1];}}
printf("%d\n",(int)res.size());for(int k=(int)res.size()-1;k>=0;k--)printf(k==(int)res.size()-1?"%d":" %d",res[k]);printf("\n");return 0;}
