#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long T;
    if(scanf("%d %lld",&N,&T)!=2) return 0;
    vector<long long> A(N);
    for(int i=0;i<N;i++){ if(scanf("%lld",&A[i])!=1) return 0; }
    long long mn=A[0], best=0;
    for(int j=1;j<N;j++){ best=max(best,A[j]-mn); mn=min(mn,A[j]); }
    long long cnt=0; mn=A[0];
    for(int j=1;j<N;j++){ if(A[j]-mn==best) cnt++; mn=min(mn,A[j]); }
    printf("%lld\n",cnt);
    return 0;
}
