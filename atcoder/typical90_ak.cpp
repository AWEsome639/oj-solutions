#include <bits/stdc++.h>
using namespace std;
int main(){int W,N;scanf("%d %d",&W,&N);
 const long long NEG=-1e18;
 vector<long long> dp(W+1,NEG),nd(W+1,NEG);dp[0]=0;
 for(int i=0;i<N;i++){int L,R;long long V;scanf("%d %d %lld",&L,&R,&V);
  nd=dp; // skip
  deque<int> dq;
  for(int w=0;w<=W;w++){
    int add=w-L; if(add>=0){ while(!dq.empty()&&dp[dq.back()]<=dp[add])dq.pop_back(); dq.push_back(add); }
    int rem=w-R-1; while(!dq.empty()&&dq.front()<=rem)dq.pop_front();
    if(!dq.empty()){ long long cand=dp[dq.front()]+V; if(cand>nd[w])nd[w]=cand; }
  }
  dp=nd;
 }
 if(dp[W]<=NEG/2)printf("-1\n");else printf("%lld\n",dp[W]);
 return 0;}
