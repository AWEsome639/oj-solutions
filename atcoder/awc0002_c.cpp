#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long M; if(scanf("%d %lld",&N,&M)!=2) return 0;
    long long ans=0;
    for(int i=0;i<N;i++){ long long A,B; scanf("%lld %lld",&A,&B);
        long long need=0;
        if(A<M){ long long diff=M-A; need=(diff+B-1)/B; }
        if(need>ans) ans=need;
    }
    printf("%lld\n",ans);
    return 0;
}
