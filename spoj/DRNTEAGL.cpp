#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;for(int tc=1;tc<=T;tc++){int N;scanf("%d",&N);long long best=-1;int bi=-1;for(int i=1;i<=N;i++){long long x,y;scanf("%lld %lld",&x,&y);long long d=x*x+y*y;if(d>best){best=d;bi=i;}}printf("Case %d: %d\n",tc,bi);}return 0;}
