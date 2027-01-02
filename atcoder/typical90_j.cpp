#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  vector<long long> s1(N+1,0), s2(N+1,0);
  for(int i=1;i<=N;i++){
    int c; long long p;
    scanf("%d %lld",&c,&p);
    s1[i]=s1[i-1]; s2[i]=s2[i-1];
    if(c==1) s1[i]+=p; else s2[i]+=p;
  }
  int Q; scanf("%d",&Q);
  while(Q--){ int l,r; scanf("%d %d",&l,&r);
    printf("%lld %lld\n", s1[r]-s1[l-1], s2[r]-s2[l-1]); }
  return 0;
}
