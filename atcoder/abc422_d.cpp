#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll K;int N;vector<ll>B;
void build(ll s,int depth){if(depth==0){B.push_back(s);return;}build(s/2,depth-1);build(s-s/2,depth-1);}
int main(){if(scanf("%d %lld",&N,&K)!=2)return 0;build(K,N);ll pw=1LL<<N;int U=(K%pw==0)?0:1;printf("%d\n",U);for(size_t i=0;i<B.size();i++)printf("%lld%c",B[i],i+1==B.size()?'\n':' ');return 0;}
