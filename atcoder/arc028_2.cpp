#include <bits/stdc++.h>
using namespace std;
int main(){ int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
  vector<int> X(N); for(int i=0;i<N;i++) scanf("%d",&X[i]);
  priority_queue<pair<int,int>> pq;
  for(int i=0;i<N;i++){
    pq.push({X[i], i+1});
    if((int)pq.size()>K) pq.pop();
    if(i+1>=K) printf("%d\n", pq.top().second);
  }
  return 0; }
