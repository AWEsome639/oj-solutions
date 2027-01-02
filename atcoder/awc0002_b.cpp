#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; long long K; if(scanf("%d %d %lld",&N,&M,&K)!=3) return 0;
    vector<long long> A(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    long long cnt=0,sum=0;
    for(int j=0;j<M;j++){ int b; scanf("%d",&b); if(A[b]<K){ cnt++; sum+=A[b]; } }
    printf("%lld %lld\n",cnt,sum);
    return 0;
}
