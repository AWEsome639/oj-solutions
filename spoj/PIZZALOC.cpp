#include <cstdio>
#include <cstdint>
using namespace std;
int K, R, M, N;
int lx[25], ly[25];
int sx[105], sy[105], sw[105];
uint64_t msk1[25], msk2[25];
long long W[105];
long long best = 0;
void dfs(int i, int cnt, uint64_t a, uint64_t b){
    if (cnt == K){ long long s=0; for(int j=0;j<N;j++) if((j<64?((a>>j)&1):((b>>(j-64))&1))) s+=W[j]; if(s>best) best=s; return; }
    if (M - i < K - cnt) return;
    for (int j = i; j < M; j++){
        dfs(j+1, cnt+1, a|msk1[j], b|msk2[j]);
    }
}
int main(){
    if (scanf("%d %d", &K, &R)!=2) return 0;
    scanf("%d", &M);
    for (int i=0;i<M;i++) scanf("%d %d", &lx[i], &ly[i]);
    scanf("%d", &N);
    for (int i=0;i<N;i++){ scanf("%d %d %d", &sx[i], &sy[i], &sw[i]); W[i]=sw[i]; }
    long long R2 = 1LL*R*R;
    for (int i=0;i<M;i++){
        uint64_t a=0,b=0;
        for (int j=0;j<N;j++){
            long long dx = lx[i]-sx[j], dy = ly[i]-sy[j];
            if (dx*dx+dy*dy <= R2){ if(j<64) a |= (uint64_t)1<<j; else b |= (uint64_t)1<<(j-64); }
        }
        msk1[i]=a; msk2[i]=b;
    }
    dfs(0,0,0,0);
    printf("%lld\n", best);
    return 0;
}
