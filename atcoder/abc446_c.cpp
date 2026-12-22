#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;
 while(T--){int N,D;scanf("%d %d",&N,&D);vector<int>A(N),B(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);for(int i=0;i<N;i++)scanf("%d",&B[i]);
  deque<pair<int,int>> q;ll total=0;
  for(int i=1;i<=N;i++){
   q.push_back(make_pair(i,A[i-1]));total+=A[i-1];
   int need=B[i-1];
   while(need>0){int take=min(need,q.front().second);q.front().second-=take;need-=take;total-=take;if(q.front().second==0)q.pop_front();}
   while(!q.empty()&&q.front().first<=i-D){total-=q.front().second;q.pop_front();}
  }
  printf("%lld\n",total);
 }
 return 0;}
