#include <bits/stdc++.h>
using namespace std;
long long g(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){int N;if(scanf("%d",&N)!=1)return 0;long long g0=0;for(int i=0;i<N;i++){long long x;scanf("%lld",&x);g0=g(g0,x);}printf("%lld\n",g0);return 0;}
