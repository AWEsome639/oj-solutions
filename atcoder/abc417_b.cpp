#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);multiset<long long> ms;for(int i=0;i<N;i++){long long a;scanf("%lld",&a);ms.insert(a);}for(int i=0;i<M;i++){long long b;scanf("%lld",&b);auto it=ms.find(b);if(it!=ms.end())ms.erase(it);}bool first=true;for(long long x:ms){if(!first)printf(" ");printf("%lld",x);first=false;}if(!first)printf("\n");return 0;}
