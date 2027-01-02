#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 0;
    long long sum=0;
    for(int i=0;i<N;i++){ long long c,d; scanf("%lld %lld",&c,&d); if(c<=K) sum+=d; }
    printf("%lld\n",sum);
    return 0;
}
