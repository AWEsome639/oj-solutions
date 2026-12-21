#include <bits/stdc++.h>
using namespace std;
int main(){int N,H,M;scanf("%d %d %d",&N,&H,&M);vector<int>A(N),B(N);for(int i=0;i<N;i++)scanf("%d %d",&A[i],&B[i]);
 const int NEG=-1000000000; vector<int> dp(H+1,NEG), ndp(H+1,NEG); dp[0]=M; int ans=0;
 for(int i=0;i<N;i++){ fill(ndp.begin(), ndp.end(), NEG); bool any=false;
   for(int h=0;h<=H;h++){ if(dp[h]<0) continue;
     if(h+A[i]<=H && dp[h]>ndp[h+A[i]]){ ndp[h+A[i]]=dp[h]; any=true; }
     if(dp[h]>=B[i] && dp[h]-B[i]>ndp[h]){ ndp[h]=dp[h]-B[i]; any=true; }
   }
   if(!any) break; dp.swap(ndp); ans++;
 }
 printf("%d\n", ans); return 0;
}
