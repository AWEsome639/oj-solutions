#include <bits/stdc++.h>
using namespace std;
int main(){int Q;if(scanf("%d",&Q)!=1)return 0;set<long long>s;
while(Q--){int t;long long x;scanf("%d %lld",&t,&x);
if(t==1)s.insert(x);
else{if(s.empty()){printf("-1\n");continue;}auto it=s.lower_bound(x);long long best=-1;
if(it!=s.end())best=*it-x;
if(it!=s.begin()){auto jt=it;--jt;long long d=x-*jt;if(best<0||d<best)best=d;}
printf("%lld\n",best);}}
return 0;}
