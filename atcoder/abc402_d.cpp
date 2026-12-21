#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<long long> cnt(N,0);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);cnt[(a+b)%N]++;}long long tot=(long long)M*(M-1)/2;for(int r=0;r<N;r++)tot-=cnt[r]*(cnt[r]-1)/2;printf("%lld\n",tot);return 0;}
