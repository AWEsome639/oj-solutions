#include <bits/stdc++.h>
using namespace std;
int main(){const long long N=1LL<<20;int q;if(scanf("%d",&q)!=1)return 0;static long long A[N];for(long long i=0;i<N;i++)A[i]=-1;set<long long> freeidx;for(long long i=0;i<N;i++)freeidx.insert(i);while(q--){int t;long long x;scanf("%d %lld",&t,&x);long long h=x%N;if(t==1){auto it=freeidx.lower_bound(h);if(it==freeidx.end())it=freeidx.begin();long long idx=*it;A[idx]=x;freeidx.erase(it);}else printf("%lld\n",A[h]);}}
