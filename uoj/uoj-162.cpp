// UOJ #162 灯泡测试 (清华集训2015)
// 标准 IO。求每个灯泡寿命排名恰为 j 的概率。
//
// 记 f_k(t)=P(L_k>t)，F_i 为 i 的寿命密度（t<=T_i 时为 0）。
// P(rank(i)=j) = ∫_{T_i}^inf F_i(t) * [x^{j-1}] prod_{k!=i} ( (1-f_k(t)) + f_k(t) x ) dt
//
// 关键：把积分区间按其它灯泡的 T 切成若干段 [a,b)。在 t 上做换元
//     v = exp(-(t-a))   =>  v 从 exp(-(b-a)) 单调到 1
// 于是 f_k = c_k * v^{lambda_k}（c_k = exp(-lambda_k(a-T_k)) <= 1）与
// 密度 lambda_i e^{-lambda_i(t-T_i)} = lam_i e^{-lam_i(a-T_i)} v^{lam_i}
// 中被积函数是 v 的多项式，次数 <= sum_{active} lambda_k + lambda_i - 1 <= 249。
// 用 ceil((deg+1)/2) 个点的 Gauss-Legendre 就是精确积分（不是数值近似），
// 而系数用"概率"递推 dp[d]=(1-f)dp[d]+f dp[d-1] 计算，全程非负、无相消，
// 精度只有 1e-16 量级 —— 避免了把 prod 展开成 e^{-Lt} 的灾难性相消。

#include <cstdio>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <vector>
#include <utility>

using namespace std;

static const int MAXN = 130;

// Gauss-Legendre nodes/weights on [-1,1], cached per n
static vector<double> gx[MAXN + 1], gw[MAXN + 1];
static bool gready[MAXN + 1];

static void build_gauss(int nn) {
    if (gready[nn]) return;
    gready[nn] = true;
    gx[nn].resize(nn);
    gw[nn].resize(nn);
    for (int i = 0; i < nn; ++i) {
        double z = cos(3.14159265358979323846 * (i + 0.75) / (nn + 0.5));
        double pp = 0.0;
        for (int it = 0; it < 100; ++it) {
            double p1 = 1.0, p2 = 0.0;
            for (int j = 0; j < nn; ++j) {
                double p3 = p2;
                p2 = p1;
                p1 = ((2.0 * j + 1.0) * z * p2 - j * p3) / (j + 1.0);
            }
            pp = nn * (z * p1 - p2) / (z * z - 1.0);
            double z1 = z;
            z = z1 - p1 / pp;
            if (fabs(z - z1) < 1e-16) break;
        }
        // recompute derivative at final z
        {
            double p1 = 1.0, p2 = 0.0;
            for (int j = 0; j < nn; ++j) {
                double p3 = p2;
                p2 = p1;
                p1 = ((2.0 * j + 1.0) * z * p2 - j * p3) / (j + 1.0);
            }
            pp = nn * (z * p1 - p2) / (z * z - 1.0);
        }
        gx[nn][i] = z;
        gw[nn][i] = 2.0 / ((1.0 - z * z) * pp * pp);
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    double T[55];
    int lam[55];
    for (int i = 0; i < n; ++i) {
        double tt, ll;
        if (scanf("%lf %lf", &tt, &ll) != 2) return 0;
        T[i] = tt;
        lam[i] = (int)floor(ll + 0.5);
    }
    int m;
    if (scanf("%d", &m) != 1) return 0;
    vector<int> qi(m), qj(m);
    vector<double> ans(m, 0.0);
    // group queries by bulb
    vector<vector<pair<int, int> > > byI(n);  // (j, query index)
    int globalDmax = 0;
    for (int q = 0; q < m; ++q) {
        int i, j;
        scanf("%d %d", &i, &j);
        --i;
        qi[q] = i;
        qj[q] = j;
        if (j >= 1 && j <= n && i >= 0 && i < n) {
            byI[i].push_back(make_pair(j, q));
            if (j - 1 > globalDmax) globalDmax = j - 1;
        }
    }

    double dp[52];
    double acc[52];
    double fv[55], cv[55];
    double vp[8];

    for (int i = 0; i < n; ++i) {
        if (byI[i].empty()) continue;
        int dmax = 0;
        for (size_t t = 0; t < byI[i].size(); ++t)
            dmax = max(dmax, byI[i][t].first - 1);
        if (dmax > n - 1) dmax = n - 1;

        // piece boundaries: T_i, then every other bulb's T strictly greater
        vector<double> bp;
        bp.push_back(T[i]);
        for (int k = 0; k < n; ++k)
            if (k != i && T[k] > T[i]) bp.push_back(T[k]);
        sort(bp.begin(), bp.end());
        bp.erase(unique(bp.begin(), bp.end()), bp.end());

        for (size_t p = 0; p < bp.size(); ++p) {
            double a = bp[p];
            bool last = (p + 1 == bp.size());
            double b = last ? 0.0 : bp[p + 1];

            // on (a,b): active k <=> T_k <= a ; inactive k <=> T_k > a
            int inactive = 0, active = 0, sumL = 0;
            for (int k = 0; k < n; ++k) {
                if (k == i) continue;
                if (T[k] > a) ++inactive;
                else { cv[active] = k; ++active; sumL += lam[k]; }
            }
            if (inactive > dmax) continue;

            int degv = sumL + lam[i] - 1;
            int nq = (degv + 2) / 2;
            if (nq < 1) nq = 1;
            if (nq > MAXN) nq = MAXN;
            build_gauss(nq);
            vector<double>& nx = gx[nq];
            vector<double>& nw = gw[nq];

            for (int t = 0; t < active; ++t) {
                int k = (int)cv[t];
                fv[t] = exp(-(double)lam[k] * (a - T[k]));
            }
            double scale = (double)lam[i] * exp(-(double)lam[i] * (a - T[i]));
            double vb = last ? 0.0 : exp(-(b - a));
            double half = 0.5 * (1.0 - vb), mid = 0.5 * (1.0 + vb);

            memset(acc, 0, sizeof(acc));
            for (int g = 0; g < nq; ++g) {
                double v = mid + half * nx[g];
                double w = nw[g] * half;
                vp[0] = 1.0;
                for (int e = 1; e <= 5; ++e) vp[e] = vp[e - 1] * v;
                for (int d = 0; d <= dmax; ++d) dp[d] = 0.0;
                dp[inactive] = 1.0;
                int cur = inactive;
                for (int t = 0; t < active; ++t) {
                    int k = (int)cv[t];
                    double f = fv[t] * vp[lam[k]];
                    double q = 1.0 - f;
                    int hi = cur + 1;
                    if (hi > dmax) hi = dmax;
                    for (int d = hi; d >= inactive; --d) {
                        double prev = (d == 0) ? 0.0 : dp[d - 1];
                        dp[d] = q * dp[d] + f * prev;
                    }
                    ++cur;
                }
                double vp0 = vp[lam[i] - 1];
                for (int d = inactive; d <= dmax; ++d)
                    acc[d] += w * vp0 * dp[d];
            }
            for (size_t t = 0; t < byI[i].size(); ++t) {
                int d = byI[i][t].first - 1;
                ans[byI[i][t].second] += scale * acc[d];
            }
        }
    }

    for (int q = 0; q < m; ++q) printf("%.10f\n", ans[q]);
    return 0;
}
