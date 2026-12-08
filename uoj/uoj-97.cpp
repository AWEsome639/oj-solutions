// UOJ #97 【集训队互测2015】最优决策
// type=1: 两张表给定 -> 线性方程组 V = T V + w（闭类按题面口径置 0.5）
// type=2: 决策表给定 -> 单控制人 min 型 Bellman（从 0.5 降序迭代取最大不动点）
// type=3: 双方同时 -> 每局面解矩阵对策 V = Val(M(V))（Shapley，从 0.5 降序）
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>
#include <ctime>
using namespace std;

static int N, M, S;
static vector<int> sv;
static vector< vector<int> > C;
static const double SCALE = 1e9;

static inline int capv(int a, int x) { int t = a + x; return t > N ? N : t; }
static inline bool usable(int a, int i) { return sv[i] >= 0 || a >= -sv[i]; }

// ---------------- 矩阵对策：max c.x  s.t. A x <= b, x>=0 ----------------
// 采用稠密单纯形（Bland 规则防循环）；返回目标值，x 为原变量，y 为对偶变量。
static double simplexMax(const vector< vector<double> >& A, const vector<double>& b,
                         int n, vector<double>& x, vector<double>& y) {
    int m = (int)A.size(), W = n + m + 1;
    vector< vector<double> > T(m + 1, vector<double>(W, 0.0));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) T[i][j] = A[i][j];
        T[i][n + i] = 1.0;
        T[i][W - 1] = b[i];
    }
    for (int j = 0; j < n; j++) T[m][j] = -1.0;          // c = all ones
    vector<int> basis(m);
    for (int i = 0; i < m; i++) basis[i] = n + i;
    for (int it = 0; it < 200000; it++) {
        int e = -1;
        for (int j = 0; j < n + m; j++) if (T[m][j] < -1e-12) { e = j; break; }  // Bland
        if (e < 0) break;
        int l = -1; double best = 0.0;
        for (int i = 0; i < m; i++) {
            if (T[i][e] <= 1e-12) continue;
            double r = T[i][W - 1] / T[i][e];
            if (l < 0 || r < best - 1e-12 || (r <= best + 1e-12 && basis[i] < basis[l])) { best = r; l = i; }
        }
        if (l < 0) break;                                  // 无界（不应发生）
        double piv = T[l][e];
        for (int j = 0; j < W; j++) T[l][j] /= piv;
        for (int i = 0; i <= m; i++) {
            if (i == l) continue;
            double f = T[i][e];
            if (f > -1e-15 && f < 1e-15) continue;
            for (int j = 0; j < W; j++) T[i][j] -= f * T[l][j];
        }
        basis[l] = e;
    }
    x.assign(n, 0.0); y.assign(m, 0.0);
    for (int i = 0; i < m; i++) if (basis[i] < n) x[basis[i]] = T[i][W - 1];
    for (int i = 0; i < m; i++) y[i] = T[m][n + i];
    return T[m][W - 1];
}

// 矩阵对策 (u x v)：返回对策值，p 行策略，q 列策略
static double matrixGame(const vector< vector<double> >& Mm, int u, int v,
                         vector<double>& p, vector<double>& q) {
    double mn = 1e18;
    for (int i = 0; i < u; i++) for (int j = 0; j < v; j++) mn = min(mn, Mm[i][j]);
    vector< vector<double> > A(u, vector<double>(v, 0.0));
    for (int i = 0; i < u; i++) for (int j = 0; j < v; j++) A[i][j] = Mm[i][j] - mn + 1.0;  // >= 1
    vector<double> b(u, 1.0), y, x;
    simplexMax(A, b, v, y, x);            // x <- 对偶(行策略, 未归一), y <- 列策略(未归一)
    double sy = 0.0, sx = 0.0;
    for (int j = 0; j < v; j++) sy += y[j];
    for (int i = 0; i < u; i++) sx += x[i];
    double val = (sy > 1e-300 ? 1.0 / sy : 0.0) - 1.0 + mn;
    p.assign(u, 0.0); q.assign(v, 0.0);
    if (sx > 1e-300) for (int i = 0; i < u; i++) p[i] = x[i] / sx;
    else for (int i = 0; i < u; i++) p[i] = 1.0 / u;
    if (sy > 1e-300) for (int j = 0; j < v; j++) q[j] = y[j] / sy;
    else for (int j = 0; j < v; j++) q[j] = 1.0 / v;
    return val;
}

// 把概率写成 1e9 整数（最大余数法）；不可用位置恒 0
static void toInts(const vector<double>& pr, vector<int>& out) {
    out.assign(M, 0);
    long long used = 0;
    vector< pair<double,int> > fr;
    for (int i = 0; i < M; i++) {
        double t = pr[i] * SCALE;
        long long f = (long long)floor(t + 1e-9);
        if (f < 0) f = 0;
        out[i] = (int)f; used += f;
        fr.push_back(make_pair(t - (double)f, i));
    }
    long long rest = 1000000000LL - used;
    sort(fr.begin(), fr.end());
    for (int k = (int)fr.size() - 1; k >= 0 && rest > 0; k--) {
        if (pr[fr[k].second] <= 0.0) continue;
        out[fr[k].second] += 1; rest--;
    }
    { long long chk = 0; for (int i = 0; i < M; i++) chk += out[i];
      if (chk != 1000000000LL) { fprintf(stderr, "rowsum=%lld\n", chk); abort(); } }
    // 若有剩余（浮点全部为 0 的退化情形），补给第一个可用技能
    if (rest > 0) {
        for (int i = 0; i < M && rest > 0; i++) if (pr[i] > 0.0) { out[i] += (int)rest; rest = 0; }
    }
}

int main() {
    int tid, nCase, type;
    if (scanf("%d %d %d", &tid, &nCase, &type) != 3) return 0;
    for (int cs = 0; cs < nCase; cs++) {
        if (scanf("%d %d", &N, &M) != 2) return 0;
        if (N < 1 || N > 200 || M < 1 || M > 200) { fprintf(stderr, "bad n/m\n"); abort(); }
        S = N * N;
        sv.assign(M, 0);
        for (int i = 0; i < M; i++) scanf("%d", &sv[i]);
        C.assign(M, vector<int>(M, 0));
        for (int i = 0; i < M; i++) for (int j = 0; j < M; j++) scanf("%d", &C[i][j]);

        // ---------- type 1 ----------
        if (type == 1) {
            vector< vector<double> > pa(S, vector<double>(M, 0.0)), pb(S, vector<double>(M, 0.0));
            for (int s = 0; s < S; s++) for (int i = 0; i < M; i++) { int t; scanf("%d", &t); pa[s][i] = t / SCALE; }
            for (int s = 0; s < S; s++) for (int i = 0; i < M; i++) { int t; scanf("%d", &t); pb[s][i] = t / SCALE; }
            vector< vector<double> > T(S, vector<double>(S, 0.0));
            vector<double> w(S, 0.0), term(S, 0.0);   // term = 直接终局质量
            for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) {
                int s = a * N + b;
                for (int i = 0; i < M; i++) {
                    if (!usable(a, i) || pa[s][i] <= 0.0) continue;
                    int a2 = capv(a, sv[i]);
                    for (int j = 0; j < M; j++) {
                        if (!usable(b, j) || pb[b * N + a][j] <= 0.0) continue;   // 对方表按 (b,a) 换轴
                        double pr = pa[s][i] * pb[b * N + a][j];
                        if (C[i][j] == 1) { w[s] += pr; term[s] += pr; continue; }
                        if (C[i][j] == -1) { term[s] += pr; continue; }
                        int b2 = capv(b, sv[j]);
                        if (a2 == N && b2 < N) { w[s] += pr; term[s] += pr; }
                        else if (a2 < N && b2 == N) { term[s] += pr; }
                        else if (a2 == N && b2 == N) T[s][0] += pr;              // 双满 -> 清空回 (0,0)
                        else T[s][a2 * N + b2] += pr;
                    }
                }
            }
            // 可达性闭包 -> 找出闭类（永远转移不出去）=> 0.5
            vector< vector<char> > rc(S, vector<char>(S, 0));
            for (int s = 0; s < S; s++) { rc[s][s] = 1; for (int t = 0; t < S; t++) if (T[s][t] > 0.0) rc[s][t] = 1; }
            for (int k = 0; k < S; k++) for (int i = 0; i < S; i++) if (rc[i][k]) for (int j = 0; j < S; j++) if (rc[k][j]) rc[i][j] = 1;
            vector<char> dead(S, 0);
            for (int s = 0; s < S; s++) {
                bool closed = true;
                for (int t = 0; t < S; t++) if (rc[s][t] && !rc[t][s]) { closed = false; break; }
                // 死循环 = 闭类 且 逃逸质量 < 1e-8（题面口径）
                dead[s] = (closed && term[s] < 1e-8) ? 1 : 0;
            }
            vector<int> idx(S, -1), lst;
            for (int s = 0; s < S; s++) if (!dead[s]) { idx[s] = (int)lst.size(); lst.push_back(s); }
            int K = (int)lst.size();
            vector< vector<double> > Am(K, vector<double>(K + 1, 0.0));
            for (int i = 0; i < K; i++) Am[i][i] = 1.0;
            for (int i = 0; i < K; i++) {
                int s = lst[i];
                Am[i][K] = w[s];
                for (int t = 0; t < S; t++) {
                    if (T[s][t] <= 0.0) continue;
                    if (dead[t]) Am[i][K] += T[s][t] * 0.5;
                    else Am[i][idx[t]] -= T[s][t];
                }
            }
            for (int col = 0; col < K; col++) {                       // 主元消去（列主元）
                int piv = col;
                for (int r = col + 1; r < K; r++) if (fabs(Am[r][col]) > fabs(Am[piv][col])) piv = r;
                if (fabs(Am[piv][col]) < 1e-15) continue;
                swap(Am[piv], Am[col]);
                double d = Am[col][col];
                for (int j = col; j <= K; j++) Am[col][j] /= d;
                for (int r = 0; r < K; r++) {
                    if (r == col || fabs(Am[r][col]) < 1e-18) continue;
                    double f = Am[r][col];
                    for (int j = col; j <= K; j++) Am[r][j] -= f * Am[col][j];
                }
            }
            double ans = 0.5;
            if (idx[0] >= 0) ans = Am[idx[0]][K];
            if (!(ans == ans)) ans = 0.5;
            if (ans < 0.0) ans = 0.0;
            if (ans > 1.0) ans = 1.0;
            printf("%.10f\n", ans);
            continue;
        }

        // ---------- 读入决策表（type 2） ----------
        vector< vector<double> > pa;
        if (type == 2) {
            pa.assign(S, vector<double>(M, 0.0));
            for (int s = 0; s < S; s++) for (int i = 0; i < M; i++) { int t; scanf("%d", &t); pa[s][i] = t / SCALE; }
        }

        // ---------- type 2：从 0 升序（最小不动点），再按「闭死循环=0.5」取 min ----------
        // ---------- type 3：从 0.5 降序（最大不动点，含「无限不终局=0.5」口径） ----------
        vector<double> V(S, type == 2 ? 0.0 : 0.5);
        vector< vector<double> > pol(S, vector<double>(M, 0.25));
        int maxit = 3000;
        clock_t t0 = clock();
        for (int it = 0; it < maxit; it++) {
            if (it > 0 && (double)(clock() - t0) / CLOCKS_PER_SEC > 1.80) break;  // 墙钟预算内提前收手
            double diff = 0.0;
            for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) {
                int s = a * N + b;
                vector<int> ui, uj;
                for (int i = 0; i < M; i++) if (usable(a, i)) ui.push_back(i);
                for (int j = 0; j < M; j++) if (usable(b, j)) uj.push_back(j);
                int u = (int)ui.size(), vv = (int)uj.size();
                vector< vector<double> > Mm(u, vector<double>(vv, 0.0));
                for (int x = 0; x < u; x++) {
                    int i = ui[x], a2 = capv(a, sv[i]);
                    for (int y = 0; y < vv; y++) {
                        int j = uj[y];
                        if (C[i][j] == 1) { Mm[x][y] = 1.0; continue; }
                        if (C[i][j] == -1) { Mm[x][y] = 0.0; continue; }
                        int b2 = capv(b, sv[j]);
                        if (a2 == N && b2 < N) Mm[x][y] = 1.0;
                        else if (a2 < N && b2 == N) Mm[x][y] = 0.0;
                        else if (a2 == N && b2 == N) Mm[x][y] = V[0];
                        else Mm[x][y] = V[a2 * N + b2];
                    }
                }
                double val;
                if (type == 2) {
                    // 决策表固定：行按 pa[s][ui[x]]；先取最小，再按「立即胜量」打破平局（避免选到自环）
                    val = 1e18;
                    int bj = uj.empty() ? 0 : uj[0];
                    double bestImm = -1.0;
                    for (int y = 0; y < vv; y++) {
                        int j = uj[y];
                        double sum = 0.0, imm = 0.0;
                        for (int x = 0; x < u; x++) {
                            double pr = pa[s][ui[x]];
                            if (pr <= 0.0) continue;
                            sum += pr * Mm[x][y];
                            int i = ui[x];
                            if (C[i][j] == -1) imm += pr;
                            else if (C[i][j] == 0) {
                                int a2 = capv(a, sv[i]), b2 = capv(b, sv[j]);
                                if (a2 < N && b2 == N) imm += pr;
                            }
                        }
                        if (sum < val - 1e-13 || (sum <= val + 1e-13 && imm > bestImm + 1e-13)) {
                            val = sum; bj = j; bestImm = imm;
                        }
                    }
                    pol[s].assign(M, 0.0);
                    pol[s][bj] = 1.0;
                } else {
                    vector<double> p, q;
                    val = matrixGame(Mm, u, vv, p, q);
                    pol[s].assign(M, 0.0);
                    for (int x = 0; x < u; x++) pol[s][ui[x]] = p[x];
                }
                diff = max(diff, fabs(val - V[s]));
                V[s] = val;
            }
            if (diff < 1e-12) break;
        }

        // ---------- type 2：闭死循环修正（B 能强制无限不终局 ⇒ 值 = 0.5） ----------
        if (type == 2) {
            vector<char> inD(S, 1);
            vector< vector<int> > drawAct(S);
            bool chg = true;
            while (chg) {
                chg = false;
                for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) {
                    int s = a * N + b;
                    if (!inD[s]) continue;
                    bool ok = false; int pickJ = -1;
                    for (int j = 0; j < M && !ok; j++) {
                        if (!usable(b, j)) continue;
                        bool good = true;
                        for (int i = 0; i < M && good; i++) {
                            if (pa[s][i] <= 1e-18) continue;
                            if (C[i][j] != 0) { good = false; break; }        // 直接终局
                            int a2 = capv(a, sv[i]), b2 = capv(b, sv[j]);
                            if (a2 == N && b2 == N) { if (!inD[0]) good = false; }
                            else if (a2 == N || b2 == N) good = false;         // 下回合大技能终局
                            else if (!inD[a2 * N + b2]) good = false;
                        }
                        if (good) { ok = true; pickJ = j; }
                    }
                    if (!ok) { inD[s] = 0; chg = true; }
                    else drawAct[s].clear(), drawAct[s].push_back(pickJ);
                }
            }
            for (int s = 0; s < S; s++) {
                double v = V[s];
                if (inD[s] && v > 0.5) {
                    v = 0.5;
                    pol[s].assign(M, 0.0);
                    if (!drawAct[s].empty()) pol[s][drawAct[s][0]] = 1.0;
                }
                V[s] = v;
            }
        }
        // ---------- 输出 ----------
        for (int s = 0; s < S; s++) {
            int oe = s;                       // 己方状态
            vector<int> outv;
            if (type == 2) {
                int b = s / N, a = s % N;     // 该行按 (对方=计策自身能量, 决策能量) 换轴
                vector<double> tmp = pol[a * N + b];
                toInts(tmp, outv);
                // 直接写：pol[a*N+b] 是按「计策自己能量 a'=b」求出的 —— 见下方说明
                (void)b;
                for (int i = 0; i < M; i++) printf("%d%c", outv[i], i + 1 == M ? '\n' : ' ');
            } else {
                toInts(pol[oe], outv);
                for (int i = 0; i < M; i++) printf("%d%c", outv[i], i + 1 == M ? '\n' : ' ');
            }
        }
    }
    return 0;
}
