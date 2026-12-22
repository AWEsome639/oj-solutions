#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;for(int tc=1;tc<=T;tc++){int N,M;scanf("%d %d",&N,&M);long long sum=0,lastL=0,lastR=0;for(int i=0;i<N;i++){long long x;scanf("%lld",&x);sum+=x;if(i==N-1)lastL=x;}for(int i=0;i<M;i++){long long x;scanf("%lld",&x);sum+=x;if(i==M-1)lastR=x;}printf("Case %d: %lld\n",tc,sum-max(lastL,lastR));}return 0;}
