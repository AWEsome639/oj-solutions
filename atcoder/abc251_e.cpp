#include <bits/stdc++.h>
using namespace std;
long long A[300005];
const long long INF=(long long)4e18;
int main(){
    int N; scanf("%d",&N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    long long best=INF;
    for(int a1=0;a1<=1;a1++){
        long long d0,d1;
        if(a1==0){ d0=0; d1=INF; } else { d0=INF; d1=A[0]; }
        for(int i=2;i<=N;i++){
            long long nd1=min(d0,d1)+A[(i-1)%N];
            long long nd0=d1;
            d0=nd0; d1=nd1;
        }
        if(a1==0) best=min(best,d1);
        else best=min(best,min(d0,d1));
    }
    printf("%lld\n",best);
    return 0;
}
