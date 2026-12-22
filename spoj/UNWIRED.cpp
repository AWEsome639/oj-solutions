#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){ll n,k,m;scanf("%lld %lld %lld",&n,&k,&m);ll rem=n-(k-1)*m;if(rem<0)rem=0;printf("%lld\n",rem/k);}return 0;}
