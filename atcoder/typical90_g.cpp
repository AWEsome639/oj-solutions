#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 vector<long long>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);
 sort(a.begin(),a.end());
 int Q;scanf("%d",&Q);
 for(int q=0;q<Q;q++){long long b;scanf("%lld",&b);
  int p=lower_bound(a.begin(),a.end(),b)-a.begin();
  long long best=LLONG_MAX;
  if(p<N)best=min(best,llabs(a[p]-b));
  if(p>0)best=min(best,llabs(a[p-1]-b));
  printf("%lld\n",best);}
 return 0;}
