#include <cstdio>
#include <cstring>

const int EDGE_MAX = 125;
const int MODV = 45989;

int head[EDGE_MAX], tail[EDGE_MAX], to[EDGE_MAX];
int base[EDGE_MAX][EDGE_MAX], tmp[EDGE_MAX][EDGE_MAX], pw[EDGE_MAX][EDGE_MAX];
int vec[EDGE_MAX], nxt[EDGE_MAX];

int n, m;
long long dist;

void mulMat(int A[][EDGE_MAX], int B[][EDGE_MAX], int C[][EDGE_MAX], int sz) {
    for (int i = 0; i < sz; ++i)
        for (int j = 0; j < sz; ++j) C[i][j] = 0;
    for (int i = 0; i < sz; ++i) {
        for (int k = 0; k < sz; ++k) {
            if (!A[i][k]) continue;
            int aik = A[i][k];
            for (int j = 0; j < sz; ++j) {
                if (!B[k][j]) continue;
                C[i][j] = (C[i][j] + (long long)aik * B[k][j]) % MODV;
            }
        }
    }
}

int main() {
    int A, B;
    scanf("%d %d %lld %d %d", &n, &m, &dist, &A, &B);
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        head[2 * i] = u;
        tail[2 * i] = v;
        head[2 * i + 1] = v;
        tail[2 * i + 1] = u;
    }
    int S = 2 * m;
    for (int i = 0; i < S; ++i)
        for (int j = 0; j < S; ++j) base[i][j] = 0;
    for (int i = 0; i < S; ++i)
        for (int j = 0; j < S; ++j)
            if (tail[i] == head[j] && j != (i ^ 1)) base[i][j] = 1; // from i to j
    if (dist == 0) {
        printf("%d\n", A == B ? 1 : 0);
        return 0;
    }
    for (int i = 0; i < S; ++i)
        for (int j = 0; j < S; ++j) pw[i][j] = (i == j);
    long long e = dist - 1;
    while (e) {
        if (e & 1) {
            mulMat(pw, base, tmp, S);
            memcpy(pw, tmp, sizeof(int) * EDGE_MAX * EDGE_MAX);
        }
        mulMat(base, base, tmp, S);
        memcpy(base, tmp, sizeof(int) * EDGE_MAX * EDGE_MAX);
        e >>= 1;
    }
    for (int i = 0; i < S; ++i) vec[i] = (head[i] == A);
    // vec <- pw * vec
    for (int i = 0; i < S; ++i) {
        long long s = 0;
        for (int j = 0; j < S; ++j) s += (long long)pw[j][i] * vec[j];
        nxt[i] = (int)(s % MODV);
    }
    long long ans = 0;
    for (int i = 0; i < S; ++i)
        if (tail[i] == B) ans += nxt[i];
    printf("%lld\n", ans % MODV);
    return 0;
}
