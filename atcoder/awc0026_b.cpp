#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long K;if(scanf("%d %lld",&N,&K)!=2)return 0;long long mine=0,rest=0;for(int i=0;i<N;i++){long long a;scanf("%lld",&a);if(mine+a<=K)mine+=a;else rest+=a;}if(mine>rest)printf("Takahashi\n");else if(mine<rest)printf("Aoki\n");else printf("Draw\n");return 0;}