#include <bits/stdc++.h>
using namespace std;
int main(){int N; long long S,C; if(scanf("%d %lld %lld",&N,&S,&C)!=3)return 0;
 long long sum=0; for(int i=0;i<N;i++){long long r; scanf("%lld",&r); sum+=r;}
 long long need=sum-S; if(need<0) need=0;
 printf("%lld\n",need*C); return 0;}
