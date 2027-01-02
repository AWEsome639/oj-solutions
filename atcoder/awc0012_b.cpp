#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long T,C,D;
    if(scanf("%d %lld %lld %lld",&N,&T,&C,&D)!=4) return 0;
    long long cost=0, per=min(C,D);
    for(int i=0;i<N;i++){ long long w; scanf("%lld",&w); if(w>=T) cost+=per; }
    printf("%lld\n",cost);
    return 0;
}
