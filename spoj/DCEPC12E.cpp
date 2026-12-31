#include <bits/stdc++.h>
using namespace std;
static long long A[105][105], B[105][105];
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%lld",&A[i][j]);
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%lld",&B[i][j]);
    static long long colA[105], rowB[105];
    for(int k=0;k<N;k++){ long long s=0; for(int i=0;i<N;i++) s+=A[i][k]; colA[k]=s; }
    for(int k=0;k<N;k++){ long long s=0; for(int j=0;j<N;j++) s+=B[k][j]; rowB[k]=s; }
    long long total=0;
    for(int k=0;k<N;k++) total+=colA[k]*rowB[k];
    int Q; scanf("%d",&Q);
    char op[4]; int i,j; long long K;
    while(Q--){
        scanf("%s %d %d %lld",op,&i,&j,&K);
        if(op[0]=='A'){ long long d=K-A[i][j]; A[i][j]=K; colA[j]+=d; }
        else { long long d=K-B[i][j]; B[i][j]=K; rowB[i]+=d; }
        total=0;
        for(int k=0;k<N;k++) total+=colA[k]*rowB[k];
        printf("%lld\n",total);
    }
    return 0;
}
