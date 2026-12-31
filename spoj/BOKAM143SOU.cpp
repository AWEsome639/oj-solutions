#include <cstdio>
typedef long long ll;
static int N;
static ll cbr[64];
static int K;
static ll cnt;
static void dfs(int idx, int left, ll rem){
    if (rem == 0){ cnt++; return; }
    if (left == 0) return;
    for (int i = idx; i <= K; i++){
        if (cbr[i] > rem) break;
        dfs(i, left - 1, rem - cbr[i]);
    }
}
int main(){
    if (scanf("%d", &N) != 1) return 0;
    K = 0;
    for (ll i = 1; i * i * i <= N; i++){ K++; cbr[K] = i * i * i; }
    cnt = 0;
    dfs(1, 5, N);
    printf("%lld\n", cnt);
    return 0;
}
