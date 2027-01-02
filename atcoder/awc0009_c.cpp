#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long T,K; if(scanf("%d %lld %lld",&N,&T,&K)!=3) return 0;
    vector<long long> H(N);
    long long mn=LLONG_MAX;
    for(int i=0;i<N;i++){ scanf("%lld",&H[i]); if(H[i]<mn) mn=H[i]; }
    long long lim=T+K+mn-1;
    long long cnt=0;
    for(int i=0;i<N;i++) if(H[i]<=lim) cnt++;
    printf("%lld\n",cnt);
    return 0;
}
