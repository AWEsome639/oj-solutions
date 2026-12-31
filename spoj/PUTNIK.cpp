#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;

static char buf[1 << 22];
static int bufLen = 0, bufPos = 0;
static inline int nextInt() {
    while (bufPos >= bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    while (bufPos < bufLen && (buf[bufPos] < '0' || buf[bufPos] > '9')) {
        bufPos++;
        if (bufPos >= bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) return -1;
        }
    }
    int v = 0;
    while (bufPos < bufLen && buf[bufPos] >= '0' && buf[bufPos] <= '9') {
        v = v * 10 + (buf[bufPos] - '0');
        bufPos++;
        if (bufPos >= bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) break;
        }
    }
    return v;
}

int main() {
    int N = nextInt();
    if (N < 0) return 0;
    vector<int> w((size_t)N * N);
    for (size_t i = 0; i < w.size(); i++) w[i] = nextInt();
    const long long INF = (long long)1e18;
    vector<long long> dp(N + 1, INF), nd(N + 1, INF);
    dp[1] = 0;
    for (int K = 1; K < N; K++) {
        for (int j = 1; j <= K + 1; j++) nd[j] = INF;
        int nk = K + 1;
        for (int j = 1; j <= K; j++) {
            if (dp[j] >= INF) continue;
            long long c = dp[j];
            long long c1 = c + w[(size_t)(nk - 1) * N + (K - 1)];
            if (c1 < nd[j]) nd[j] = c1;
            long long c2 = c + w[(size_t)(nk - 1) * N + (j - 1)];
            if (c2 < nd[K]) nd[K] = c2;
        }
        for (int j = 1; j <= K + 1; j++) dp[j] = nd[j];
    }
    long long best = INF;
    for (int j = 1; j <= N; j++) if (dp[j] < best) best = dp[j];
    printf("%lld\n", best);
    return 0;
}
