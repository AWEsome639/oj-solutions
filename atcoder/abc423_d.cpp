#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll K;if(scanf("%d %lld",&N,&K)!=2)return 0;vector<ll>A(N),B(N),C(N);for(int i=0;i<N;i++)scanf("%lld %lld %lld",&A[i],&B[i],&C[i]);
 priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>> pq;ll inside=0,prev=0;
 for(int i=0;i<N;i++){ll t=max(A[i],prev);
   while(!pq.empty()&&pq.top().first<=t){inside-=pq.top().second;pq.pop();}
   while(inside+C[i]>K){ t=pq.top().first; while(!pq.empty()&&pq.top().first<=t){inside-=pq.top().second;pq.pop();} }
   printf("%lld\n",t); pq.push(make_pair(t+B[i],C[i])); inside+=C[i]; prev=t; }
 return 0;}
