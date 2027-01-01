#include <bits/stdc++.h>
using namespace std;
static long long T_all(long long q,long long N){
    long long C=N-1-q;
    if(C>=q-1) return q*(q+1)/2;
    long long a=C+1; // 个数 p=0..C
    long long s=a*(a+1)/2; // sum (p+1)
    long long cnt=q-1-C;
    return s+cnt*(N-q);
}
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> A(N);
    for(auto &x:A) scanf("%d",&x);
    long long total=0;
    for(int q=1;q<N;q++) total+=T_all(q,N);
    vector<vector<int>> pos(N+1);
    for(int j=0;j<N;j++){ if(A[j]<=N) pos[A[j]].push_back(j); }
    long long same=0;
    for(int v=1;v<=N;v++){
        auto &P=pos[v];
        int m=(int)P.size();
        if(m<2) continue;
        vector<long long> pre(m+1,0);
        for(int i=0;i<m;i++) pre[i+1]=pre[i]+(P[i]+1);
        for(int i=1;i<m;i++){
            long long q=P[i];
            long long C=N-1-q;
            int idx=(int)(upper_bound(P.begin(),P.begin()+i,C)-P.begin());
            long long s=pre[idx];
            long long cnt=i-idx;
            same+=s+cnt*(N-q);
        }
    }
    printf("%lld\n",total-same);
    return 0;
}
