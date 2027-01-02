#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long L,W; if(scanf("%d %lld %lld",&N,&L,&W)!=3) return 0;
    long long lo=L-W, hi=L+W, cnt=0;
    for(int i=0;i<N;i++){ long long d; scanf("%lld",&d); if(d>=lo&&d<=hi) cnt++; }
    printf("%lld\n",cnt);
    return 0;
}
