#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 0;
    long long cnt=0;
    for(int i=0;i<N;i++){ long long A,B; scanf("%lld %lld",&A,&B); if(A*B>=K) cnt++; }
    printf("%lld\n",cnt);
    return 0;
}
