#include <bits/stdc++.h>
using namespace std;
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;vector<long long>d;
for(long long i=1;i*i<=N;i++)if(N%i==0){d.push_back(i);if(i!=N/i)d.push_back(N/i);}
sort(d.begin(),d.end());for(long long x:d)printf("%lld\n",x);return 0;}
