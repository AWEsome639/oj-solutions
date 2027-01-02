#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  vector<ll> A(N),B(N);
  for(int i=0;i<N;i++) scanf("%lld %lld",&A[i],&B[i]);
  ll best=0;
  for(int sa=-1;sa<=1;sa+=2){
    for(int sb=-1;sb<=1;sb+=2){
      ll tot=0;
      for(int i=0;i<N;i++){
        ll v=sa*A[i]+sb*B[i];
        if(v>0) tot+=v;
      }
      if(tot>best) best=tot;
    }
  }
  printf("%lld\n",best);
  return 0;
}
