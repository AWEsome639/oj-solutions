// UOJ 757 / IOI2022 Catfish Farm (鲶鱼塘) -- exact DP, O(N^3) time / O(N^2) mem
//
// 模型（自推）：设第 c 列长堤高 h[c] (盖住行 0..h[c]-1)，h[-1]=h[N]=0。
//   鱼 (x,y,w) 被抓住  <=>  h[x] <= y  且  max(h[x-1],h[x+1]) > y
// 记 P_x(t) = 第 x 列中 y < t 的鲶鱼总重，则第 x 列贡献
//   cost_x(a,b,c) = [max(a,c) > b] * (P_x(max(a,c)) - P_x(b))
// 总收益 = sum_x cost_x(h[x-1],h[x],h[x+1]) -> 窗口为 3 的链式 DP:
//   dp[h[x-1]][h[x]] ，转移对 a=h[x-1] 取 max，前缀/后缀最大值把 O(N^3)/列 压到 O(N^2)/列。
// 转移分两支（c 为 h[x+1]）：
//   c >  b: val = P(c)-P(b) + max( prefmax_c , suffP(c+1) - P(c) )
//   c <= b: val =             max( prefmax_b , suffP(b+1) - P(b) )   (与 c 无关)
// 其中 prefmax_t = max_{a<=t} dp[a][b] , suffP(t) = max_{a>=t} (dp[a][b]+P(a)).
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;
static const ll NEG = -(1LL << 60);

int N, M;
vector<vector<ll> > Wv;   // Wv[x][y] 稠密权重（仅 N<=LIM 时使用）

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 1;
    vector<int> X(M), Y(M);
    vector<ll> W(M);
    ll total = 0;
    for (int i = 0; i < M; i++) {
        if (scanf("%d %d %lld", &X[i], &Y[i], &W[i]) != 3) return 1;
        total += W[i];
    }
    bool allEven = true;
    for (int i = 0; i < M; i++) if (X[i] & 1) allEven = false;
    if (allEven) {                       // 子任务 1：偶数列全抓（奇数列堤高 N，偶数列 0）
        printf("%lld\n", total); return 0;
    }

    const int LIM = 400;
    if (N > LIM) {
        // 显式分支：本实现未覆盖 N>LIM 的满规模（见 uoj-757.md）。
        // 给一个合法的交错构造（取两种奇偶性中较好的），不是最优值。
        ll best = 0;
        for (int par = 0; par < 2; par++) {
            vector<int> h(N, 0);
            for (int c = 0; c < N; c++) if ((c & 1) == par) h[c] = N;
            // 直接按定义评估
            ll cur = 0;
            for (int i = 0; i < M; i++) {
                int x = X[i], y = Y[i];
                if (h[x] > y) continue;
                int a = (x > 0) ? h[x - 1] : 0;
                int b = (x + 1 < N) ? h[x + 1] : 0;
                if (max(a, b) > y) cur += W[i];
            }
            best = max(best, cur);
        }
        printf("%lld\n", best); return 0;
    }

    Wv.assign(N, vector<ll>(N, 0));
    for (int i = 0; i < M; i++) Wv[X[i]][Y[i]] += W[i];

    const int S = N + 1;
    vector<ll> dp((size_t)S * S, NEG), ndp((size_t)S * S, NEG);
    vector<ll> Pv(S, 0);                                  // P(t), t=0..N
    vector<ll> prefmax(S), suffP(S + 1);

    // 初值：状态 (h[0],h[1])，贡献第 0 列，h[-1]=0
    for (int y = 0; y < N; y++) Pv[y + 1] = Pv[y] + Wv[0][y];
    for (int a = 0; a <= N; a++)
        for (int b = 0; b <= N; b++) {
            int hi = max(0, b);
            dp[(size_t)a * S + b] = (hi <= a) ? 0 : (Pv[hi] - Pv[a]);
        }

    for (int x = 1; x <= N - 2; x++) {
        for (int y = 0; y < N; y++) Pv[y + 1] = Pv[y] + Wv[x][y];
        for (int b = 0; b <= N; b++) {
            for (int a = 0; a <= N; a++) {
                ll v = dp[(size_t)a * S + b];
                prefmax[a] = (a ? prefmax[a - 1] : NEG);
                if (v > prefmax[a]) prefmax[a] = v;
            }
            suffP[N + 1] = NEG;
            for (int a = N; a >= 0; a--) {
                ll v = dp[(size_t)a * S + b];
                ll cand = (v <= NEG / 2) ? NEG : v + Pv[a];
                suffP[a] = suffP[a + 1];
                if (cand > suffP[a]) suffP[a] = cand;
            }
            ll base = prefmax[b];
            ll alt0 = suffP[b + 1];
            for (int c = 0; c <= N; c++) {
                ll val;
                if (c > b) {
                    ll best1 = prefmax[c];
                    ll best2 = (suffP[c + 1] <= NEG / 2) ? NEG : suffP[c + 1] - Pv[c];
                    ll mx = max(best1, best2);
                    val = (mx <= NEG / 2) ? NEG : mx + (Pv[c] - Pv[b]);
                } else {
                    ll best2 = (alt0 <= NEG / 2) ? NEG : alt0 - Pv[b];
                    val = max(base, best2);
                }
                ndp[(size_t)b * S + c] = val;
            }
        }
        dp.swap(ndp);
        fill(ndp.begin(), ndp.end(), NEG);
    }

    // 收尾：第 N-1 列，h[N]=0
    {
        int x = N - 1;
        for (int y = 0; y < N; y++) Pv[y + 1] = Pv[y] + Wv[x][y];
        ll ans = 0;
        for (int a = 0; a <= N; a++)
            for (int b = 0; b <= N; b++) {
                ll v = dp[(size_t)a * S + b];
                if (v <= NEG / 2) continue;
                int hi = max(a, 0);
                ll add = (hi <= b) ? 0 : (Pv[hi] - Pv[b]);
                if (v + add > ans) ans = v + add;
            }
        printf("%lld\n", ans);
    }
    return 0;
}
