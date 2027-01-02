#include <bits/stdc++.h>
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    std::vector<std::vector<long long>> A(N,std::vector<long long>(N));
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%lld",&A[i][j]);
    long long sum=0;
    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){
            long long best=LLONG_MAX;
            for(int k=0;k<N;k++){
                if(k==i||k==j) continue;
                long long c=A[i][k]+A[k][j];
                if(c<best) best=c;
            }
            if(best<A[i][j]){ printf("-1\n"); return 0; }
            if(best>A[i][j]) sum+=A[i][j];
        }
    }
    printf("%lld\n",sum);
    return 0;
}
