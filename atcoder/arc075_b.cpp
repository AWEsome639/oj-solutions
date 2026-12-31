#include <bits/stdc++.h>
using namespace std;
int main(){long long n,A,B;scanf("%lld %lld %lld",&n,&A,&B);vector<long long>h(n);
 for(auto&v:h)scanf("%lld",&v);
 long long lo=0,hi=(long long)2e9;
 while(hi-lo>1){long long mid=lo+(hi-lo)/2;__int128 need=0;
  for(long long v:h){long long rem=v-B*mid;if(rem>0)need+=((__int128)rem+(A-B)-1)/(A-B);}
  if(need<=mid)hi=mid;else lo=mid;}
 printf("%lld\n",hi);return 0;}
