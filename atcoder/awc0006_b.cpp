#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K,T; if(scanf("%d %lld %lld",&N,&K,&T)!=3) return 0;
    long long sum=0;
    for(int i=0;i<N;i++){ long long d,r; scanf("%lld %lld",&d,&r); if(r>=K*d) sum+=r; }
    printf("%s\n", sum>=T?"Yes":"No");
    return 0;
}
