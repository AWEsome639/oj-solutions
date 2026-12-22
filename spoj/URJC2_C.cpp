#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int N;long long K;if(scanf("%d %lld",&N,&K)!=2)break;for(int i=0;i<N;i++){long long Ni;scanf("%lld",&Ni);puts(K>Ni?"Yes, it blends!":"Well, it mostly blended");}}return 0;}
