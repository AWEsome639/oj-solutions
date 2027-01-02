#include <bits/stdc++.h>
using namespace std;
int main(){int N; long long L,R; if(scanf("%d %lld %lld",&N,&L,&R)!=3)return 0;
 long long best=LLONG_MIN, cur=0;
 for(int i=0;i<N;i++){ long long t; scanf("%lld",&t);
  long long v = (t>=L&&t<=R) ? 1 : -1;
  if(i==0 || cur<0) cur=v; else cur+=v;
  if(i==0) best=cur; else best=max(best,cur);
 }
 printf("%lld\n",best); return 0;}
