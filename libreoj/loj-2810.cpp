#include <bits/stdc++.h>
using namespace std;

// COCI 2014.11.29 T4 "COCI".
// Let s_i = a_i + b_i, and c_i in [0,650] be the round-3 score.
// Constraint: a_A > a_B && b_A > b_B  =>  c_A >= c_B.
//
// Best rank of i: set c_i = 650. Every strict dominator j (a_j>a_i && b_j>b_i)
// must have c_j >= 650, everyone else can take 0.
//   best_i = 1 + #{j: a_j>a_i, b_j>b_i} + #{j: not dominator, j!=i, s_j > s_i+650}
// (dominators automatically satisfy s_j > s_i.)
//
// Worst rank of i: set c_i = 0. Every strictly dominated j (a_j<a_i && b_j<b_i)
// must have c_j <= 0, everyone else gets 650.
//   dominated j always have s_j < s_i, so they never beat i.
//   worst_i = 1 + #{j!=i: not dominated, s_j + 650 > s_i}
//           = #{j: s_j >= s_i-649} - #{j: dominated, s_j >= s_i-649}.

static int cnt[651][651];
static int suf2[652][652]; // sum over a'>=a, b'>=b
static int ps[652][652];
static int pre2[651][651]; // sum over a'<a, b'<b
static int R[651][651];    // a'>a, b'>b, s' > s+650
static int W[651][651];    // a'<a, b'<b, s' <= s-650
static int rowSuf[651][652];
static int rowPre[651][651];
static int freqS[1310];
static int sufS[1312]; // sufS[t] = #{j: s_j >= t}
static int farr[2000];
static int garr[2000];
static int bestAns[651][651], worstAns[651][651];
static int qa[500005], qb[500005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        qa[i] = a; qb[i] = b;
        cnt[a][b]++;
        freqS[a + b]++;
    }
    // 2D suffix: suf2[a][b] = sum_{a'>=a, b'>=b} cnt
    for (int a = 651; a >= 0; a--)
        for (int b = 652 - 1; b >= 0; b--) {
            if (a > 650 || b > 650) { suf2[a][b] = 0; continue; }
            int v = cnt[a][b];
            v += suf2[a + 1][b] + suf2[a][b + 1] - suf2[a + 1][b + 1];
            suf2[a][b] = v;
        }
    // 2D prefix: pre2[a][b] = sum_{a'<a, b'<b} cnt
    for (int a = 0; a <= 650; a++)
        for (int b = 0; b <= 650; b++)
            ps[a + 1][b + 1] = cnt[a][b];
    for (int a = 1; a <= 651; a++)
        for (int b = 1; b <= 651; b++)
            ps[a][b] += ps[a - 1][b] + ps[a][b - 1] - ps[a - 1][b - 1];
    for (int a = 0; a <= 650; a++)
        for (int b = 0; b <= 650; b++)
            pre2[a][b] = ps[a][b];
    // row suffix / prefix sums over b
    for (int a = 0; a <= 650; a++) {
        int run = 0;
        for (int b = 650; b >= 0; b--) { run += cnt[a][b]; rowSuf[a][b] = run; }
        rowSuf[a][651] = 0;
        run = 0;
        for (int b = 0; b <= 650; b++) { run += cnt[a][b]; rowPre[a][b] = run; }
    }
    // R[a][b] = sum_{a'>a, b'>b, a'+b' > a+b+650} cnt[a'][b']
    // For a fixed a: f_a[T] = sum_{a'>a} rowSuf[a'][T-a'+1]; R[a][b] = f_a[a+b+650].
    memset(farr, 0, sizeof(farr));
    for (int a = 650; a >= 0; a--) {
        if (a < 650) {
            int ap = a + 1;
            for (int T = a; T <= a + 650; T++)
                farr[T] += rowSuf[ap][T - a];
        }
        for (int b = 0; b <= 650; b++) {
            int T = a + b + 650;
            R[a][b] = (T <= 1950) ? farr[T] : 0;
        }
    }
    // W[a][b] = sum_{a'<a, b'<b, a'+b' <= a+b-650} cnt[a'][b']
    // For fixed a: g_a[T] = sum_{a'<a} rowPre[a'][T-a']; W[a][b] = g_a[a+b-650].
    memset(garr, 0, sizeof(garr));
    for (int a = 0; a <= 650; a++) {
        if (a > 0) {
            int ap = a - 1;
            for (int T = ap; T <= ap + 650; T++)
                garr[T] += rowPre[ap][T - ap];
        }
        for (int b = 0; b <= 650; b++) {
            int T = a + b - 650;
            int v = (T >= 0) ? garr[T] : 0;
            if (a == 650) v -= cnt[0][b]; // a'=0 gives distance exactly 650: need b'<b
            W[a][b] = v;
        }
    }
    // suffix counts over s
    for (int s = 1300; s >= 0; s--) sufS[s] = sufS[s + 1] + freqS[s];
    for (int a = 0; a <= 650; a++) {
        for (int b = 0; b <= 650; b++) {
            if (!cnt[a][b]) continue;
            int s = a + b;
            int P = (a + 1 <= 650 && b + 1 <= 650) ? suf2[a + 1][b + 1] : 0;
            int total650 = (s + 651 <= 1300) ? sufS[s + 651] : 0;
            int Q = total650 - R[a][b];
            bestAns[a][b] = 1 + P + Q;
            int t = s - 649;
            int U = (t <= 0) ? n : (t > 1300 ? 0 : sufS[t]);
            int V = pre2[a][b] - W[a][b];
            worstAns[a][b] = U - V;
        }
    }
    // buffered output
    string out;
    char buf[40];
    for (int i = 0; i < n; i++) {
        int a = qa[i], b = qb[i];
        int len = snprintf(buf, sizeof(buf), "%d %d\n", bestAns[a][b], worstAns[a][b]);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
