#include <bits/stdc++.h>
using namespace std;
int main(){
  int Q; if(scanf("%d",&Q)!=1) return 0;
  deque<long long> dq;
  while(Q--){
    int t; scanf("%d",&t);
    if(t==1){ long long x; scanf("%lld",&x); dq.push_front(x); }
    else if(t==2){ long long x; scanf("%lld",&x); dq.push_back(x); }
    else { int x; scanf("%d",&x); printf("%lld\n", dq[(size_t)(x-1)]); }
  }
  return 0;
}
