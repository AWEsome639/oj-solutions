#include <bits/stdc++.h>
using namespace std;
int main(){int N; long long P; if(scanf("%d %lld",&N,&P)!=2)return 0;
 double tot=0;
 for(int i=0;i<N;i++){long long x,v; scanf("%lld %lld",&x,&v); if(x==P) continue;
   tot += (double)v/(double)llabs(x-P); }
 printf("%.10f\n",tot); return 0;}
