// LOJ 6872 「THUPC 2023 初赛」背包
// 完全背包（每种物品任意多个），体积和恰为 V，最大化价值和；不可达输出 -1。
// 约束：n<=50, v_i<=1e5, c_i<=1e6, q<=1e5, V∈[1e11,1e12]（**无模数**）
//
// ============================ 自己推导 ============================
// 记物品 p 为 c/v 最大者（并列任取，实现里并列取 v_p 最小以缩小状态数）。
//
// [1] 把“最大化价值”化成“最小化损失”。
//     定义损失 L_i = c_p * v_i - c_i * v_p >= 0        （p 密度最大 <=> 全部 L_i >= 0）
//     对任意多重集 M（体积 S，价值 W）：
//         Σ L_i a_i = c_p * Σ v_i a_i - v_p * Σ c_i a_i = c_p * S - v_p * W
//     即  W = (c_p * S - Σ L_i a_i) / v_p。
//     所以 S 固定为 V 时，W 最大 <=> 总损失 Ltot = Σ L_i a_i 最小。整数问题被完整保留。
//
// [2] 只需按“模 v_p 的剩余类”求最小损失。
//     物品 p 自身 L_p = 0 且体积恰为 v_p：往任何方案里加一个 p，体积 +v_p、损失 +0。
//     于是若某多重集体积 S ≡ V (mod v_p) 且 S <= V，就能用 (V-S)/v_p 个 p 补到恰好 V
//     而不增加损失。因此对每个剩余类 r 记
//         M[r] = min{ Σ L_i a_i : Σ v_i a_i ≡ r (mod v_p) }（分母只看剩余类，不管体积）
//     显然任何体积恰为 V 的方案都有 Ltot >= M[V mod v_p]；反之 [3] 证明该下界可取到。
//     ⇒ 答案 = (c_p * V - M[V mod v_p]) / v_p。
//
// [3] 这个下界可取到：M[r] 的“见证体积”S_r <= (v_p-1)*maxv <= 1e10 < 1e11 <= V。
//     证明：M[r] 是剩余类图（点=剩余类 0..v_p-1，每个物品一条边：r -> (r+v_i)%v_p，
//     边权 (损失 L_i, 体积 v_i)）上从 0 到 r 的最短路，按 (损失, 体积) 字典序取最小。
//     若这条最短路重复访问了同一个剩余类，取两次访问之间的那段子路径，其体积是 v_p 的正倍数
//     （>0）、损失 >= 0：损失 >0 时删掉它损失严格变小（矛盾）；损失 =0 时删掉损失不变而体积变小
//     （与“体积也取最小”矛盾）。故最优见证无重复点，是简单路，边数 <= v_p-1；
//     每条边体积 <= maxv ⇒ S_r <= (v_p-1)*maxv <= (1e5-1)*1e5 < 1e10 < 1e11 <= V。
//     于是补齐份数 (V-S_r)/v_p >= 0，是合法整数。⇒ 下界可达，公式精确。
//
// [4] 可解性：可达的剩余类恰是 gcd(v_1..v_n) 的倍数（剩余类子群 =
//     <v_i mod v_p> = gcd(v_p, v_1..v_n) 的倍数）。结合 [3] 的体积足够小补齐
//     ⇒ “存在方案” <=> g = gcd 全体 v_i 满足 g | V。否则输出 -1。
//
// [5] 整除性（保证上面除法没有小数）：M[r] = Σ L_i a_i，而
//     L_i ≡ -c_i v_p ≡ 0 (mod v_p)？不——需要更细：
//     L_i = c_p v_i - c_i v_p ≡ c_p v_i (mod v_p)，故 M[r] ≡ c_p * S_r ≡ c_p * V (mod v_p)，
//     因此 c_p*V - M[r] 是 v_p 的整数倍，除法精确。
//
// [6] 溢出：c_p*V <= 1e6*1e12 = 1e18 < 9.22e18（long long 安全）；
//     M[r] <= (v_p-1) * max_i L_i <= 1e5 * (1e6*1e5) = 1e16（安全）；
//     S_r <= 1e10（安全）。全部用 long long。无位运算，故无 shift-UB 隐患。
//
// 复杂度：Dijkstra O(v_p * n * log) 一次；每个询问 O(1)。空间 O(v_p + n)。
// =================================================================

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;  // 4e18 < LLONG_MAX，够大且加边权不溢出

static ll gcdll(ll a, ll b) {
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;

    vector<ll> v(n), c(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%lld %lld", &v[i], &c[i]) != 2) return 0;
    }

    // 全体体积的 gcd：可行性的充要条件（[4]）
    ll g = 0;
    for (int i = 0; i < n; ++i) g = gcdll(g, v[i]);

    // 选密度最大的 p；并列时取 v 最小者以缩小状态数（见 [1]：并列项 L=0，任取都满足 L_i>=0）
    int p = 0;
    for (int i = 1; i < n; ++i) {
        ll lhs = c[i] * v[p];   // c_i * v_p
        ll rhs = c[p] * v[i];   // c_p * v_i
        if (lhs > rhs || (lhs == rhs && v[i] < v[p])) p = i;
    }
    const ll vp = v[p], cp = c[p];

    // loss[i] = L_i，恒 >= 0（这是 p 为最大密度者的等价刻画）
    vector<ll> loss(n);
    ll maxv = 0;
    for (int i = 0; i < n; ++i) {
        loss[i] = cp * v[i] - c[i] * vp;
        // 自检：L_i 必须非负，否则说明 p 选错（不 clamp，直接暴露）
        if (loss[i] < 0) { fprintf(stderr, "FATAL: negative loss\n"); return 1; }
        maxv = max(maxv, v[i]);
    }

    // 剩余类图上的 Dijkstra：点 = 0..vp-1，边权按 (损失, 体积) 字典序最小
    vector<ll> distLoss((size_t)vp, INF), distVol((size_t)vp, INF);
    typedef pair<ll, pair<ll, ll> > State;  // (损失, (体积, 剩余类))，priority_queue 为最大堆
    priority_queue<State, vector<State>, greater<State> > pq;
    distLoss[0] = 0; distVol[0] = 0;
    pq.push(State(0, make_pair(0LL, 0LL)));
    while (!pq.empty()) {
        State top = pq.top(); pq.pop();
        ll dl = top.first, dv = top.second.first, u = top.second.second;
        if (dl != distLoss[(size_t)u] || dv != distVol[(size_t)u]) continue;  // 懒惰删除
        for (int i = 0; i < n; ++i) {
            ll nl = dl + loss[i];
            ll nv = dv + v[i];
            ll nu = (u + v[i] % vp) % vp;  // u < vp <= 1e5，v_i <= 1e5：不会溢出
            if (nl < distLoss[(size_t)nu] ||
                (nl == distLoss[(size_t)nu] && nv < distVol[(size_t)nu])) {
                distLoss[(size_t)nu] = nl;
                distVol[(size_t)nu] = nv;
                pq.push(State(nl, make_pair(nv, nu)));
            }
        }
    }

    string out;
    out.reserve((size_t)q * 14);
    char buf[32];
    for (int i = 0; i < q; ++i) {
        ll V;
        if (scanf("%lld", &V) != 1) return 0;
        ll rem = V % vp;
        // 不可行 <=> g ∤ V（[4]）。distLoss==INF 理论上是同一件事的另一面，保留兜底分支但不改判据。
        if (V % g != 0 || distLoss[(size_t)rem] >= INF) {
            out += "-1\n";
            continue;
        }
        // [3] 已证 distVol[rem] <= (vp-1)*maxv < 1e11 <= V；此处显式校验，不做静默 clamp
        assert(distVol[(size_t)rem] <= V);
        ll ans = (cp * V - distLoss[(size_t)rem]) / vp;  // [5] 整除
        snprintf(buf, sizeof(buf), "%lld\n", ans);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
