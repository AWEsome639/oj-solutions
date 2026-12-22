#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct State{ll loss;int idx;int m;};
struct Cmp{bool operator()(const State&a,const State&b)const{return a.loss>b.loss;}};
int main(){int N;ll K;int X;if(scanf("%d %lld %d",&N,&K,&X)!=3)return 0;vector<ll>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);sort(A.begin(),A.end(),greater<ll>());
 vector<ll> d(N);for(int i=0;i<N;i++)d[i]=A[0]-A[i];
 priority_queue<State,vector<State>,Cmp> pq;
 string out;out.reserve((size_t)X*16);
 ll base=K*A[0];
 out+=to_string(base);out+='\n';
 if(N>=2)pq.push({d[1],1,1});
 int printed=1;
 while(printed<X&&!pq.empty()){State s=pq.top();pq.pop();
   out+=to_string(base-s.loss);out+='\n';printed++;
   if((ll)s.m<K)pq.push({s.loss+d[s.idx],s.idx,s.m+1});
   if(s.idx+1<N)pq.push({s.loss-d[s.idx]+d[s.idx+1],s.idx+1,s.m});
 }
 fputs(out.c_str(),stdout);return 0;}
