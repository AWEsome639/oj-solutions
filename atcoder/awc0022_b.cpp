#include <bits/stdc++.h>
using namespace std;
int main(){int N,T;long long M;if(scanf("%d %lld %d",&N,&M,&T)!=3)return 0;long long need=0;for(int i=0;i<N;i++){int a;scanf("%d",&a);if(a<T)need+=T-a;}if(need>M)printf("-1\n");else printf("%lld\n",need);return 0;}