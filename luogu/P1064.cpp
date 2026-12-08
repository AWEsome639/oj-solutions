#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int N,m;if(scanf("%d %d",&N,&m)!=2)return 0;
static int v[64],p[64],q[64];std::vector<int> child[64];
for(int i=1;i<=m;i++){scanf("%d %d %d",&v[i],&p[i],&q[i]);if(q[i])child[q[i]].push_back(i);}
static long long dp[32005];
for(int i=1;i<=m;i++){if(q[i])continue;
 int c=child[i].size();
 static long long nd[32005];for(int j=0;j<=N;j++)nd[j]=dp[j];
 // option 1: main only
 long long w0=(long long)v[i], val0=(long long)v[i]*p[i];
 for(int j=N;j>=w0;j--)nd[j]=std::max(nd[j],dp[j-(int)w0]+val0);
 if(c>=1){int a=child[i][0];long long w1=w0+v[a],val1=val0+(long long)v[a]*p[a];
  for(int j=N;j>=w1;j--)nd[j]=std::max(nd[j],dp[j-(int)w1]+val1);}
 if(c>=2){int b=child[i][1];long long w2=w0+v[b],val2=val0+(long long)v[b]*p[b];
  for(int j=N;j>=w2;j--)nd[j]=std::max(nd[j],dp[j-(int)w2]+val2);
  long long w3=w0+v[child[i][0]]+v[b],val3=val0+(long long)v[child[i][0]]*p[child[i][0]]+(long long)v[b]*p[b];
  for(int j=N;j>=w3;j--)nd[j]=std::max(nd[j],dp[j-(int)w3]+val3);}
 for(int j=0;j<=N;j++)dp[j]=nd[j];}
printf("%lld\n",dp[N]);return 0;}
