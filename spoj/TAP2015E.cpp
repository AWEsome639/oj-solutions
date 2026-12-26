#include <bits/stdc++.h>
using namespace std;

static const int MAXS = 130;
static int D;
static double A[MAXS][MAXS], B[MAXS][MAXS];
static double vec[MAXS], nvec[MAXS];

static int N, K, G;
static long long M;
static int Cval[6], Pct[6];
static int cntState[MAXS][6];
static int stateId[20000];
static int powBase[8];

static int combSmall[5][5];
static int factSmall[5];

static void genStates(int pos, int rem, int cur[6]) {
    if (pos == K - 1) {
        cur[pos] = rem;
        int code = 0;
        for (int v = 0; v < K; v++) {
            cntState[D][v] = cur[v];
            code += cur[v] * powBase[v];
        }
        stateId[code] = D++;
        return;
    }
    for (int x = 0; x <= rem; x++) {
        cur[pos] = x;
        genStates(pos + 1, rem - x, cur);
    }
}

// options for optimal subsets in a state
static int optS[20][6], optSum[20], optW[20];

// enumerate non-empty count vectors s <= cnt, choose those minimizing |sum-G|
static int bestDiff;
static int nOpt;
static void genSub(int v, const int cnt[6], int curS[6], int sumCookies, int weight) {
    if (v == K) {
        int totalSel = 0;
        for (int i = 0; i < K; i++) totalSel += curS[i];
        if (totalSel == 0) return;
        int diff = abs(sumCookies - G);
        if (diff < bestDiff) {
            bestDiff = diff;
            nOpt = 0;
        }
        if (diff == bestDiff) {
            for (int i = 0; i < K; i++) optS[nOpt][i] = curS[i];
            optSum[nOpt] = sumCookies;
            optW[nOpt] = weight;
            nOpt++;
        }
        return;
    }
    for (int x = 0; x <= cnt[v]; x++) {
        curS[v] = x;
        genSub(v + 1, cnt, curS, sumCookies + x * Cval[v], weight * combSmall[cnt[v]][x]);
    }
}

int main() {
    // small combinatorics
    for (int n = 0; n <= 4; n++) {
        combSmall[n][0] = combSmall[n][n] = 1;
        for (int k = 1; k < n; k++) combSmall[n][k] = combSmall[n - 1][k - 1] + combSmall[n - 1][k];
    }
    factSmall[0] = 1;
    for (int i = 1; i <= 4; i++) factSmall[i] = factSmall[i - 1] * i;

    while (scanf("%d %d %d %lld", &N, &K, &G, &M) == 4) {
        for (int i = 0; i < K; i++) {
            char pstr[32];
            scanf("%d %31s", &Cval[i], pstr);
            // parse decimal with two digits after '.'
            const char* dot = strchr(pstr, '.');
            int val = 0;
            if (dot) {
                int ip = 0;
                for (const char* q = pstr; q < dot; q++) if (*q >= '0' && *q <= '9') ip = ip * 10 + (*q - '0');
                int fp = 0, cntd = 0;
                for (const char* q = dot + 1; *q && cntd < 2; q++, cntd++) if (*q >= '0' && *q <= '9') fp = fp * 10 + (*q - '0');
                while (cntd < 2) { fp *= 10; cntd++; }
                val = ip * 100 + fp;
            } else {
                val = atoi(pstr) * 100;
            }
            Pct[i] = val;
        }

        powBase[0] = 1;
        for (int i = 1; i <= K + 1; i++) powBase[i] = powBase[i - 1] * (N + 1);
        for (int i = 0; i < 20000; i++) stateId[i] = -1;
        D = 0;
        int cur[6] = {0};
        genStates(0, N, cur);

        int dim = D + 1;
        memset(A, 0, sizeof(A));
        double initProb[MAXS];

        for (int si = 0; si < D; si++) {
            int* cnt = cntState[si];
            // initial multinomial distribution
            double pr0 = factSmall[N];
            for (int i = 0; i < K; i++) pr0 /= factSmall[cnt[i]];
            for (int i = 0; i < K; i++) {
                for (int z = 0; z < cnt[i]; z++) pr0 *= (Pct[i] / 100.0);
            }
            initProb[si] = pr0;

            bestDiff = INT_MAX; nOpt = 0;
            int curS[6] = {0};
            genSub(0, cnt, curS, 0, 1);
            int totW = 0;
            double expReward = 0;
            for (int o = 0; o < nOpt; o++) {
                totW += optW[o];
                expReward += (double)optW[o] * optSum[o];
            }
            expReward /= totW;
            A[si][D] = expReward;

            for (int o = 0; o < nOpt; o++) {
                int base[6];
                int sel = 0;
                for (int i = 0; i < K; i++) {
                    sel += optS[o][i];
                    base[i] = cnt[i] - optS[o][i];
                }
                double baseProb = (double)optW[o] / totW;
                int curA[6] = {0};
                // multinomial coefficient sel! / prod a_i!
                // enumerate and compute coefficient via recursive factor; simple: enumerate and compute at leaf
                // use helper with precomputed factorial
                // we'll do recursive lambda below
                function<void(int,int,double)> dfs = [&](int v, int rem, double pref) {
                    if (v == K - 1) {
                        curA[v] = rem;
                        int coeff = factSmall[sel];
                        for (int i = 0; i < K; i++) coeff /= factSmall[curA[i]];
                        double prob = coeff;
                        for (int i = 0; i < K; i++) {
                            double p = Pct[i] / 100.0;
                            for (int z = 0; z < curA[i]; z++) prob *= p;
                        }
                        int code = 0;
                        for (int i = 0; i < K; i++) code += (base[i] + curA[i]) * powBase[i];
                        int ni = stateId[code];
                        A[si][ni] += baseProb * prob;
                        return;
                    }
                    for (int x = 0; x <= rem; x++) {
                        curA[v] = x;
                        dfs(v + 1, rem - x, pref);
                    }
                };
                dfs(0, sel, 1.0);
            }
        }
        A[D][D] = 1.0;

        // vector = [initProb, 0]
        for (int i = 0; i < dim; i++) vec[i] = (i < D ? initProb[i] : 0.0);
        long long e = M;
        while (e > 0) {
            if (e & 1LL) {
                for (int j = 0; j < dim; j++) {
                    double s = 0;
                    for (int i = 0; i < dim; i++) s += vec[i] * A[i][j];
                    nvec[j] = s;
                }
                for (int j = 0; j < dim; j++) vec[j] = nvec[j];
            }
            e >>= 1;
            if (e == 0) break;
            for (int i = 0; i < dim; i++) {
                for (int j = 0; j < dim; j++) B[i][j] = 0;
            }
            for (int i = 0; i < dim; i++) {
                for (int k = 0; k < dim; k++) {
                    double aik = A[i][k];
                    if (aik == 0.0) continue;
                    for (int j = 0; j < dim; j++) B[i][j] += aik * A[k][j];
                }
            }
            for (int i = 0; i < dim; i++)
                for (int j = 0; j < dim; j++) A[i][j] = B[i][j];
        }
        double ans = vec[D] / (double)M;
        printf("%.6f\n", ans);
    }
    return 0;
}
