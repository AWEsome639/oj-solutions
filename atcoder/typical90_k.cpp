#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);
 vector<array<long long,3>> jobs(N);int Dmax=0;
 for(int i=0;i<N;i++){long long D,C,S;scanf("%lld %lld %lld",&D,&C,&S);jobs[i]={D,C,S};if(D>Dmax)Dmax=(int)D;}
 sort(jobs.begin(),jobs.end());
 const long long NEG=-1;
 vector<long long> dp(Dmax+1,NEG);dp[0]=0;
 for(int i=0;i<N;i++){long long D=jobs[i][0],C=jobs[i][1],S=jobs[i][2];
   for(int d=Dmax;d>=0;d--){ if(dp[d]<0)continue; long long nd=d+C; if(nd<=D)dp[nd]=max(dp[nd],dp[d]+S); }
 }
 long long ans=0;for(int d=0;d<=Dmax;d++)if(dp[d]>ans)ans=dp[d];
 printf("%lld\n",ans);return 0;}
