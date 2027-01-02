#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    long long minE=LLONG_MAX;
    for(int i=0;i<N;i++){ long long e; scanf("%lld",&e); if(e<minE) minE=e; }
    long long sumC=0;
    for(int j=0;j<M;j++){ long long c; scanf("%lld",&c); sumC+=c; }
    printf("%lld\n",minE*sumC);
    return 0;
}
