#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long T,E;if(scanf("%d %lld %lld",&N,&T,&E)!=3)return 0;vector<long long>p(N);for(int i=0;i<N;i++)scanf("%lld",&p[i]);sort(p.begin(),p.end());long long cost=0;int cnt=0;for(int i=0;i<N;i++){long long c=p[i]*T;if(cost+c<=E){cost+=c;cnt++;}else break;}printf("%d\n",cnt);return 0;}