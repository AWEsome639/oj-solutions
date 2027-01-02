#include <bits/stdc++.h>
using namespace std;
int main(){
  int D; if(scanf("%d",&D)!=1) return 0;
  long long X; scanf("%lld",&X);
  vector<long long> p(D+2); p[1]=X;
  for(int i=2;i<=D;i++){ long long a; scanf("%lld",&a); p[i]=p[i-1]+a; }
  int Q; scanf("%d",&Q);
  while(Q--){ int s,t; scanf("%d %d",&s,&t);
    if(p[s]>p[t]) printf("%d\n",s);
    else if(p[t]>p[s]) printf("%d\n",t);
    else printf("Same\n"); }
  return 0;
}
