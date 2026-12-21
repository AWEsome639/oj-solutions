#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>P(N+1),A(N+1),B(N+1);vector<ll> prefB(N+1,0);
 for(int i=1;i<=N;i++){scanf("%d %d %d",&P[i],&A[i],&B[i]);prefB[i]=prefB[i-1]+B[i];}
 const int T=1000;
 vector<vector<int>> g(N+2, vector<int>(T+1));
 for(int t=0;t<=T;t++) g[N+1][t]=t;
 for(int i=N;i>=1;i--){ for(int t=0;t<=T;t++){ int nt; if(t<=P[i]) nt=t+A[i]; else nt=t-B[i]; if(nt<0)nt=0; g[i][t]=g[i+1][nt]; } }
 int Q;scanf("%d",&Q);
 while(Q--){ ll X;scanf("%lld",&X);
   if(X<=T){ printf("%d\n", g[1][(int)X]); }
   else { ll need=X-T; int k=(int)(lower_bound(prefB.begin(),prefB.end(),need)-prefB.begin());
     if(k>N) printf("%lld\n", X-prefB[N]);
     else { ll t=X-prefB[k]; printf("%d\n", g[k+1][(int)t]); } } }
 return 0;}
