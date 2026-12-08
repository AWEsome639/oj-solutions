// LOJ 2017 「SCOI2016」围棋
// 计数 n*m 棋盘（每格 3 态）里「存在某 2*c 窗口与模板完全相同」的棋盘数。
// 补集：逐行 DP，状态 = 上一行内容（3^m 个）。对一行 r 记 mt(r)=哪些窗口的
// c 个格子等于模板上排（位掩码），mb(r) 同理下排。则
//   f'(r') = Σ_{r: mt(r) & mb(r') == 0} f(r) = G[full ^ mb(r')]
// 其中 G[S] = Σ_{mask ⊆ S} H[mask],  H[mask] = Σ_{r: mt(r)=mask} f(r)
// 一次子集 zeta 变换 O(2^w * w)（w = m-c+1 ≤ 12）即可，单行 O(3^m)。
// 校验：3 1 1 2 / B,W / B,B 应输出 6 5（手算一致）。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;

static ll pw3[64];
static int pow3[32];

int main() {
    int n, m, c, q;
    if (scanf("%d %d %d %d", &n, &m, &c, &q) != 4) return 0;
    pow3[0] = 1;
    for (int i = 1; i <= 20; i++) pow3[i] = pow3[i - 1] * 3;
    pw3[0] = 1;
    for (int i = 1; i <= 60; i++) pw3[i] = pw3[i - 1] * 3 % MOD;
    int total = pow3[m];  // 3^m 种行
    int w = m - c + 1;
    vector<vector<int> > templ(q);
    for (int i = 0; i < q; i++) {
        templ[i].resize(2 * c);
        char buf[16];
        scanf("%s", buf);
        for (int j = 0; j < c; j++)
            templ[i][j] = (buf[j] == 'W' ? 0 : (buf[j] == 'B' ? 1 : 2));
        scanf("%s", buf);
        for (int j = 0; j < c; j++)
            templ[i][c + j] = (buf[j] == 'W' ? 0 : (buf[j] == 'B' ? 1 : 2));
    }
    ll allBoards = 1;
    for (ll i = 0; i < (ll)n * m; i++) allBoards = allBoards * 3 % MOD;

    if (n < 2 || w <= 0) {
        for (int i = 0; i < q; i++) printf("0\n");
        return 0;
    }
    // 预处理每个行 r 每个窗口的 base-3 编码
    int winCnt = w;
    vector<int> win((size_t)total * winCnt);
    {
        int digits[16];
        for (int r = 0; r < total; r++) {
            int x = r;
            for (int j = 0; j < m; j++) { digits[j] = x % 3; x /= 3; }
            for (int j = 0; j < winCnt; j++) {
                int code = 0;
                for (int k = c - 1; k >= 0; k--) code = code * 3 + digits[j + k];
                win[(size_t)r * winCnt + j] = code;
            }
        }
    }
    int maskN = 1 << winCnt;
    vector<int> mt(total), mb(total), H(maskN), G(maskN), f(total, 1), f2(total);
    for (int qi = 0; qi < q; qi++) {
        // 模板两排的窗口编码
        int codeTop = 0, codeBot = 0;
        for (int k = c - 1; k >= 0; k--) codeTop = codeTop * 3 + templ[qi][k];
        for (int k = c - 1; k >= 0; k--) codeBot = codeBot * 3 + templ[qi][c + k];
        for (int r = 0; r < total; r++) {
            int at = 0, ab = 0;
            const int *wp = &win[(size_t)r * winCnt];
            for (int j = 0; j < winCnt; j++) {
                if (wp[j] == codeTop) at |= (1 << j);
                if (wp[j] == codeBot) ab |= (1 << j);
                mt[r] = at; mb[r] = ab;
            }
        }
        for (int r = 0; r < total; r++) f[r] = 1;
        for (int row = 2; row <= n; row++) {
            memset(&H[0], 0, sizeof(int) * maskN);
            for (int r = 0; r < total; r++) {
                int &h = H[mt[r]];
                int v = h + f[r];
                if (v >= MOD) v -= MOD;
                h = v;
            }
            memcpy(&G[0], &H[0], sizeof(int) * maskN);
            for (int bit = 0; bit < winCnt; bit++) {
                int step = 1 << bit;
                for (int s = 0; s < maskN; s++)
                    if (s & step) {
                        int v = G[s] + G[s ^ step];
                        if (v >= MOD) v -= MOD;
                        G[s] = v;
                    }
            }
            int full = maskN - 1;
            for (int r = 0; r < total; r++) f2[r] = G[full ^ mb[r]];
            f.swap(f2);
        }
        ll avoid = 0;
        for (int r = 0; r < total; r++) { avoid += f[r]; if (avoid >= MOD) avoid -= MOD; }
        ll ans = (allBoards - avoid) % MOD;
        if (ans < 0) ans += MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
