#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;long long s=0;for(int i=0;i<N;i++){int p;scanf("%d",&p);if(p>=K)s+=p;}printf("%lld\n",s);return 0;}