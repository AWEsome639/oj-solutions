#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long M,D; if(scanf("%d %lld %lld",&N,&M,&D)!=3) return 0;
    long long cnt=0;
    for(int i=0;i<N;i++){ long long t; scanf("%lld",&t); if(t>M){ long long diff=t-M; cnt+=(diff+D-1)/D; } }
    printf("%lld\n",cnt);
    return 0;
}
