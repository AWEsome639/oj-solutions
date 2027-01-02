#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<long long>d(N);for(int i=0;i<N;i++)scanf("%lld",&d[i]);sort(d.rbegin(),d.rend());if(M>=N)printf("0\n");else printf("%lld\n",d[M]);return 0;}