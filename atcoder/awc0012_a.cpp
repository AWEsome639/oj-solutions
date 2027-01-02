#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long T; if(scanf("%d %lld",&N,&T)!=2) return 0;
    vector<long long> H(N),C(N);
    for(int i=0;i<N;i++) scanf("%lld",&H[i]);
    for(int i=0;i<N;i++) scanf("%lld",&C[i]);
    long long sum=0;
    for(int i=0;i<N;i++) if(H[i]<=T) sum+=C[i];
    printf("%lld\n",sum);
    return 0;
}
