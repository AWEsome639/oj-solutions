#include <bits/stdc++.h>
// abc068 D: choose N=50; with K=50q+r start from (50-r) copies of (49+q-r)
// and r copies of (100+q-r). Reverse-step argument: after K ops every element
// has been chosen c_i times with balanced c_i, terminal state is all 49.
int main(){
    long long K;
    if(scanf("%lld",&K)!=1) return 0;
    const int N=50;
    long long q=K/N, r=K%N;
    printf("%d\n",N);
    for(int i=0;i<N;i++){
        long long x = (i < N-(int)r) ? (49+q-r) : (100+q-r);
        printf("%lld%c",x,i+1<N?' ':'\n');
    }
    return 0;
}
