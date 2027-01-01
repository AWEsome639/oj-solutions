#include <cstdio>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        static long long P[10005];
        for(int i=0;i<N;i++) scanf("%lld",&P[i]);
        long long x=0;
        for(int i=0;i<N;i++){
            long long K; scanf("%lld",&K);
            x ^= P[i] % (K+1);
        }
        puts(x ? "Amit" : "Mishra");
    }
    return 0;
}
