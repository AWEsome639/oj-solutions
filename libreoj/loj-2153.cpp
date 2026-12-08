#include <cstdio>
#include <vector>
using namespace std;

int main(){
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    int M = 1 << N;
    vector<int> mask, cnt;
    for (int m = 0; m < M; m++) {
        if (m & (m << 1)) continue;          /* no two kings side by side in a row */
        mask.push_back(m);
        cnt.push_back(__builtin_popcount((unsigned)m));
    }
    int S = (int)mask.size();
    vector<vector<char> > ok(S, vector<char>(S, 0));
    for (int i = 0; i < S; i++)
        for (int j = 0; j < S; j++) {
            int a = mask[i], b = mask[j];
            if (a & b) continue;             /* same column */
            if (a & (b << 1)) continue;      /* upper-right / lower-left */
            if (a & (b >> 1)) continue;      /* upper-left / lower-right */
            ok[i][j] = 1;
        }
    vector<vector<long long> > cur(S, vector<long long>(K + 1, 0)), nxt;
    int zeroIdx = 0;
    for (int i = 0; i < S; i++) if (mask[i] == 0) zeroIdx = i;
    cur[zeroIdx][0] = 1;                     /* no row placed yet */
    for (int r = 0; r < N; r++) {
        nxt.assign(S, vector<long long>(K + 1, 0));
        for (int i = 0; i < S; i++) {
            for (int k = 0; k <= K; k++) {
                if (cur[i][k] == 0) continue;
                for (int j = 0; j < S; j++) {
                    if (!ok[i][j]) continue;
                    int kk = k + cnt[j];
                    if (kk > K) continue;
                    nxt[j][kk] += cur[i][k];
                }
            }
        }
        cur.swap(nxt);
    }
    long long ans = 0;
    for (int i = 0; i < S; i++) ans += cur[i][K];
    printf("%lld\n", ans);
    return 0;
}
