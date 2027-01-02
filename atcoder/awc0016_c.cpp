#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long L,R,T;
    if(scanf("%d %lld %lld %lld",&N,&L,&R,&T)!=4) return 0;
    long long bp=LLONG_MAX, bs=-1; int bidx=-1;
    for(int i=1;i<=N;i++){
        long long p,s; scanf("%lld %lld",&p,&s);
        if(p<L||p>R||s<T) continue;
        if(bidx<0 || p<bp || (p==bp && s>bs)){ bp=p; bs=s; bidx=i; }
    }
    printf("%d\n",bidx);
    return 0;
}
