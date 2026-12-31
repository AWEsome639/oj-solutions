#include <bits/stdc++.h>
using namespace std;

static const int MOD = 10007;
static const int MAXN = 1005;

int N;
static int gBR[MAXN][MAXN];  // count by (bottom row, right col)
static int gTR[MAXN][MAXN];  // count by (top row, right col)
static int gTL[MAXN][MAXN];  // count by (top row, left col)
static int gBL[MAXN][MAXN];  // count by (bottom row, left col)
static long long rightCnt[MAXN], bottomCnt[MAXN], leftCnt[MAXN], topCnt[MAXN];
static int Pbr[MAXN][MAXN];  // Pbr[i][j] = sum_{r<i, c<j} gBR[r][c]
static int Qtr[MAXN][MAXN];  // Qtr[i][j] = sum_{r>i, c<j} gTR[r][c]

int main() {
    if (scanf("%d", &N) != 1) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) { char buf[MAXN]; if (scanf("%s", buf) != 1) return 0; g[i] = buf; }

    // ---- (bottom, right): heights up, scan left -> right
    {
        vector<int> H(N, 0), f(N, 0), st;
        st.reserve(N);
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) H[j] = (g[i][j] == 'C') ? H[j] + 1 : 0;
            st.clear();
            for (int j = 0; j < N; j++) {
                while (!st.empty() && H[st.back()] >= H[j]) st.pop_back();
                int prev = st.empty() ? -1 : st.back();
                f[j] = (int)(((prev >= 0) ? f[prev] : 0) + (long long)H[j] * (j - prev));
                int cnt = f[j] - (H[j] > 0 ? 1 : 0);
                gBR[i][j] = cnt % MOD;
                rightCnt[j] = (rightCnt[j] + gBR[i][j]) % MOD;
                bottomCnt[i] = (bottomCnt[i] + gBR[i][j]) % MOD;
                st.push_back(j);
            }
        }
    }
    // ---- (top, right): heights down, scan left -> right
    {
        vector<int> V(N, 0), f(N, 0), st;
        st.reserve(N);
        for (int i = N - 1; i >= 0; i--) {
            for (int j = 0; j < N; j++) V[j] = (g[i][j] == 'C') ? V[j] + 1 : 0;
            st.clear();
            for (int j = 0; j < N; j++) {
                while (!st.empty() && V[st.back()] >= V[j]) st.pop_back();
                int prev = st.empty() ? -1 : st.back();
                f[j] = (int)(((prev >= 0) ? f[prev] : 0) + (long long)V[j] * (j - prev));
                int cnt = f[j] - (V[j] > 0 ? 1 : 0);
                gTR[i][j] = cnt % MOD;
                st.push_back(j);
            }
        }
    }
    // ---- (bottom, left): heights up, scan right -> left
    {
        vector<int> H(N, 0), f(N, 0), st;
        st.reserve(N);
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) H[j] = (g[i][j] == 'C') ? H[j] + 1 : 0;
            st.clear();
            for (int j = N - 1; j >= 0; j--) {
                while (!st.empty() && H[st.back()] >= H[j]) st.pop_back();
                int nxt = st.empty() ? N : st.back();
                f[j] = (int)(((nxt < N) ? f[nxt] : 0) + (long long)H[j] * (nxt - j));
                int cnt = f[j] - (H[j] > 0 ? 1 : 0);
                gBL[i][j] = cnt % MOD;
                st.push_back(j);
            }
        }
    }
    // ---- (top, left): heights down, scan right -> left
    {
        vector<int> V(N, 0), f(N, 0), st;
        st.reserve(N);
        for (int i = N - 1; i >= 0; i--) {
            for (int j = 0; j < N; j++) V[j] = (g[i][j] == 'C') ? V[j] + 1 : 0;
            st.clear();
            for (int j = N - 1; j >= 0; j--) {
                while (!st.empty() && V[st.back()] >= V[j]) st.pop_back();
                int nxt = st.empty() ? N : st.back();
                f[j] = (int)(((nxt < N) ? f[nxt] : 0) + (long long)V[j] * (nxt - j));
                int cnt = f[j] - (V[j] > 0 ? 1 : 0);
                gTL[i][j] = cnt % MOD;
                leftCnt[j] = (leftCnt[j] + gTL[i][j]) % MOD;
                topCnt[i] = (topCnt[i] + gTL[i][j]) % MOD;
                st.push_back(j);
            }
        }
    }

    for (int i = 0; i < N; i++) {
        long long run = 0;
        for (int j = 0; j < N; j++) {
            run += gBR[i][j];
            Pbr[i + 1][j + 1] = (int)((Pbr[i][j + 1] + run) % MOD);
        }
    }
    for (int i = N - 1; i >= 0; i--) {
        long long run = 0;
        for (int j = 0; j < N; j++) {
            run += gTR[i][j];
            Qtr[i][j + 1] = (int)((Qtr[i + 1][j + 1] + run) % MOD);
        }
    }

    long long px = 0, py = 0, pxy = 0;
    {
        vector<long long> suf(N + 1, 0);
        for (int k = N - 1; k >= 0; k--) suf[k] = (suf[k + 1] + leftCnt[k]) % MOD;
        for (int k = 0; k + 1 < N; k++) px = (px + rightCnt[k] * suf[k + 1]) % MOD;
    }
    {
        vector<long long> suf(N + 1, 0);
        for (int k = N - 1; k >= 0; k--) suf[k] = (suf[k + 1] + topCnt[k]) % MOD;
        for (int k = 0; k + 1 < N; k++) py = (py + bottomCnt[k] * suf[k + 1]) % MOD;
    }
    // term1: A above-left of B  -> A.bottom < B.top, A.right < B.left
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (gTL[i][j]) pxy = (pxy + (long long)gTL[i][j] * Pbr[i][j]) % MOD;
    // term2: A below-left of B  -> A.top > B.bottom, A.right < B.left
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (gBL[i][j]) pxy = (pxy + (long long)gBL[i][j] * Qtr[i + 1][j]) % MOD;

    long long ans = ((px + py - pxy) % MOD + MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
