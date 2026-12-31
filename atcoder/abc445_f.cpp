#include <bits/stdc++.h>
using namespace std;
const long long INF=(long long)1e18;
int N;
vector<vector<long long>> mul(vector<vector<long long>>&A,vector<vector<long long>>&B){
 vector<vector<long long>>R(N,vector<long long>(N,INF));
 for(int i=0;i<N;i++)for(int k=0;k<N;k++){if(A[i][k]>=INF)continue;long long a=A[i][k];
  for(int j=0;j<N;j++){if(B[k][j]>=INF)continue;long long v=a+B[k][j];if(v<R[i][j])R[i][j]=v;}}
 return R;}
int main(){long long K;scanf("%d %lld",&N,&K);
 vector<vector<long long>>C(N,vector<long long>(N));
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)scanf("%lld",&C[i][j]);
 vector<vector<long long>>R(N,vector<long long>(N,INF));
 for(int i=0;i<N;i++)R[i][i]=0;
 vector<vector<long long>>M=C;
 while(K>0){if(K&1)R=mul(R,M);K>>=1;if(K>0)M=mul(M,M);}
 for(int i=0;i<N;i++)printf("%lld\n",R[i][i]);
 return 0;}
