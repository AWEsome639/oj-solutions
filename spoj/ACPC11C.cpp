#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        vector<long long> L(N);
        long long tot=0;
        for(int i=0;i<N;i++){ scanf("%lld",&L[i]); tot+=L[i]; }
        vector<long long> pre(N+1,0);
        for(int i=0;i<N;i++) pre[i+1]=pre[i]+L[i];
        long long best=-1;
        for(int k=1;k<=N;k++){
            long long c;
            if(k==1) c=tot-L[0];
            else if(k==N) c=tot-L[N-1];
            else {
                long long dL=pre[k-1], dR=tot-pre[k];
                c=(dL<dR?dL:dR)+tot-L[k-1];
            }
            if(best<0||c<best) best=c;
        }
        printf("%lld\n", best);
    }
    return 0;
}
