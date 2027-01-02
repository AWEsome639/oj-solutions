#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;long long R;if(scanf("%d %d %lld",&N,&M,&R)!=3)return 0;long long s=0;for(int i=0;i<N;i++){long long t;scanf("%lld",&t);s+=t;}printf("%lld\n",s+M*R);return 0;}