#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  vector<long long> c(N);
  for(int i=0;i<N;i++) scanf("%lld",&c[i]);
  sort(c.begin(),c.end());
  vector<long long> pre(N+1,0);
  for(int i=0;i<N;i++) pre[i+1]=pre[i]+c[i];
  int Q; scanf("%d",&Q);
  while(Q--){ long long X; scanf("%lld",&X);
    int k=(int)(upper_bound(pre.begin(),pre.end(),X)-pre.begin())-1;
    if(k<0) k=0;
    printf("%d\n",k); }
  return 0;
}
