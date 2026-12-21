#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<int>P(N+1);for(int i=1;i<=N;i++)scanf("%d",&P[i]);
 vector<int> up(N+2,1), asc(N+3,1), down(N+3,1);
 for(int i=2;i<=N;i++) up[i]=(P[i-1]<P[i])?up[i-1]+1:1;
 for(int i=N-1;i>=1;i--) asc[i]=(P[i]<P[i+1])?asc[i+1]+1:1;
 for(int i=N-1;i>=1;i--) down[i]=(P[i]>P[i+1])?down[i+1]+1:1;
 long long ans=0;
 for(int p=2;p<=N-1;p++){ if(P[p-1]<P[p] && P[p]>P[p+1]){ int v=p+down[p]-1; long long starts=up[p]-1; long long u=(v<=N)?asc[v]-1:0; ans+=starts*u; } }
 printf("%lld\n",ans);return 0;}
