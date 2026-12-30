#include <cstdio>
#include <string>
#include <algorithm>
static int nx[305][3], fail[305], val[305], nodes=1;
static int dp[305], ndp[305];
int main(){ int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
 for(int i=0;i<nodes;i++){ nx[i][0]=nx[i][1]=nx[i][2]=-1; val[i]=0; fail[i]=0; }
 for(int t=0;t<N;t++){ char buf[32]; scanf("%s",buf); int cur=0;
  for(char*p=buf;*p;p++){ int c=*p-'A'; if(nx[cur][c]==-1){ nx[cur][c]=nodes; for(int q=0;q<3;q++) nx[nodes][q]=-1; val[nodes]=0; fail[nodes]=0; nodes++; } cur=nx[cur][c]; }
  val[cur]++; }
 // BFS build fail
 int queue_[305], qh=0, qt=0;
 for(int c=0;c<3;c++){ if(nx[0][c]==-1) nx[0][c]=0; else { fail[nx[0][c]]=0; queue_[qt++]=nx[0][c]; } }
 while(qh<qt){ int u=queue_[qh++]; val[u]+=val[fail[u]];
  for(int c=0;c<3;c++){ int v=nx[u][c]; if(v==-1){ nx[u][c]=nx[fail[u]][c]; } else { fail[v]=nx[fail[u]][c]; queue_[qt++]=v; } } }
 const int NEG=-1000000000;
 for(int i=0;i<nodes;i++) dp[i]=NEG; dp[0]=0;
 for(int step=0;step<K;step++){ for(int i=0;i<nodes;i++) ndp[i]=NEG;
  for(int i=0;i<nodes;i++){ if(dp[i]==NEG) continue;
   for(int c=0;c<3;c++){ int v=nx[i][c]; int cand=dp[i]+val[v]; if(cand>ndp[v]) ndp[v]=cand; } }
  for(int i=0;i<nodes;i++) dp[i]=ndp[i]; }
 int ans=0; for(int i=0;i<nodes;i++) if(dp[i]>ans) ans=dp[i];
 printf("%d\n", ans);
 return 0;}
