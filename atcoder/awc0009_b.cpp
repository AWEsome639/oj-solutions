#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long S,C; if(scanf("%d %lld %lld",&N,&S,&C)!=3) return 0;
    long long miss=0;
    for(int i=0;i<N;i++){ long long H,P; scanf("%lld %lld",&H,&P); if(S>=H){ S+=P-H; } else miss++; }
    printf("%lld\n",miss*C);
    return 0;
}
