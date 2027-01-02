#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 0;
    vector<long long> A(N),B(N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    for(int i=0;i<N;i++) B[i]=A[i];
    for(int i=1;i<N;i++){ long long need=B[i-1]-K; if(need>B[i]) B[i]=need; }
    for(int i=N-2;i>=0;i--){ long long need=B[i+1]-K; if(need>B[i]) B[i]=need; }
    long long add=0;
    for(int i=0;i<N;i++) add+=B[i]-A[i];
    printf("%lld\n",add);
    return 0;
}
