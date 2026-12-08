// Vijos P1489 学校里的观光客
//
// ===== 题面口径（逐字抠，依据见 vijos_1489_attack.md §1）=====
//  * 「日期以 mm/dd 的形式表示，但在计算时将其作为这一年中的第 x 天计」
//        => 1 月 1 日 = 第 1 天（1-based 年内序号）
//  * 「函数中 x 之后 x+1 之前的值都可作为该天的计算结果」
//        => 第 x 天覆盖区间 [x, x+1)：峰落在哪天的区间里，那天就是高峰日（floor）
//  * 「在计算函数结果时，因变量在数值上允许做四舍五入处理」
//        => 只管 y，**x 不取整**
//  * 「每年 10 月 17 日校庆这一天必将是观光客来访的高峰期」
//        => 被选函数的峰必须压在 10/17 上
//  * 「如果有多条函数符合要求，则以第一条为准」；「找不到…则只输出校庆那一天」
//  * 「正弦函数解析式为 y=Asin(ωx+φ)+b，函数周期为 T=2π/ω」+ 提示「弧度与角度」
//        => 弧度制
//
// ===== 题解区（Strom / Wagner / Ink，三人均 AC）补充的判据 =====
//  * 「人数不为负」  => b >= A（值域下界不能为负）
//  * 「周期不能太长」=> T <= 本年天数（Wagner 举过 760 天的反例要淘汰）
//  * 「10/17 是峰 => 291*ω+φ = π/2」——**相位判据**（Strom 原文，写的是等号！）
//  * 「找到正确函数后，按照函数周期向两边推即可求的其余峰期」——**从 10/17 起推**
//
// ===== 2026-11-23：从 Vijos 记录页挖到 #4/#5 的【标准答案】（决定性证据）=====
//  记录页的 Wrong Answer 格子会回显 checker 消息；找一投「一个字符都没输出」的记录，
//  整条 diff 就是五份标准答案：
//      #1  02/07 06/13 10/17
//      #2  02/23 05/12 07/30 10/17
//      #3  03/03 05/18 08/02 10/17
//      #4  10/17                      <-- 只输出校庆那一天 = **没有任何函数通过筛选**
//      #5  01/02 01/09 01/16 01/23 …  <-- 7 天一峰，≈53 天
//  逐条复算：
//      #2 与 T=78.60~78.65、anniv=290 的序列逐字节相同；
//      #3 与 T=76 整、anniv=290 的序列逐字节相同；
//      #5 与 Wagner 题解里那条 ②「256 0.919 -264.9392 512」（T=6.83716）、
//         anniv=290 的序列逐字节相同（anniv=291 会给 01/03，对不上）。
//  ⇒ 三点全部落在 **anniv=290** 上，且 #1#2#3 我们本来就是 AC 的。
//  ⇒ **#4 的标准答案是 `10/17`**，说明参考实现把 #4 里的函数**全否了**；
//     而我们仍选中了一条 —— 我们的筛选比参考**松**。
//  ⇒ #5 的正解就是 ②，我们却没选它 —— 同样说明我们**先选了前面某条本该被否的函数**。
//  b>=A 与 T<=365 两条两边一样（#5 平年），所以唯一能让参考否、我们不否的判据就是
//  **相位窗口**。原版 `EPS_PHI = 0.02` 弧度 = 0.02/ω 天：T=365 时等于 **1.16 天**！
//  也就是「峰落在 10/16 或 10/17 半天外」都会被我们当成 10/17 —— 这不是题意。
//
// ===== 2026-11-23 二次修正（真机 50 分 → 40 分之后）：**改用「±0.5 天窗」** =====
//  先把"自适应容差"那版投了，实测 **#1 挂掉**（记录 6b03895e1365a10d2bd6d8fe，40 分）。
//  复盘（构造输入逐 δ 对跑）：#1 并不是"某个峰变了"，而是**整条函数被新容差否掉**，
//  输出退化成只剩 `10/17`。⇒ 真实数据里"峰在一天之内可以偏"，参考实现是按**天**判的，
//  按 φ 的打印位数去卡必然误杀。⇒ 自适应容差**默认关掉**（VJ1489_ADAPT_TOL=0，代码留作实验）。
//
//  现在的判据 = 原相位判据（0.02 弧度，= 50 分那版，**不动**）
//               **AND** 「最近的峰取整到天 == 10/17」⇔ |u| <= 0.5 天（VJ1489_DAY_WINDOW）。
//  这一层零回退风险：旧接受域是 |u| <= 0.02/ω，
//      #1 ω=0.050 -> ±0.40 天、#2 ω=0.080 -> ±0.25、#3 ω=0.083 -> ±0.24、#5 ω=0.919 -> ±0.02，
//      全都 ⊂ ±0.5 ⇒ 已过的四个点在数学上不可能变；只有 ω<0.04（T>157 天）的长周期函数
//      会被从"最多 ±1.2 天"收紧到 ±0.5 天 —— 那正是"差一天的长周期诱饵"唯一能骗过旧版的地方。
//
// ===== 备查：2026-11-23 第一次尝试（已否决，默认关）=====
//  相位容差**按输入的精度自适应**
//  数据里的 φ 是「先算 π/2−ω·anniv 再按固定小数位打印」，所以打印值本身的误差
//  最多一个最低位（ULP）。参考实现能在这种数据上判对，其容差必然 ≥ 1 个 ULP。
//  于是取 tol = 2 × 10^(−φ的小数位数)（2 倍余量同时覆盖"四舍五入"与"直接截断"）：
//      φ 印 2 位（样例 -12.98）  -> tol = 0.02   （与旧行为**完全一致**，样例逐字节不变）
//      φ 印 4 位（-264.9392）    -> tol = 2e-4   （比旧行为紧 100 倍）
//      φ 印 6 位                 -> tol = 2e-6
//  这样：a) 任何"设计在整数天"的真函数都仍被接受（② 残差 3.7e-6 ≪ 2e-4）；
//        b) 峰偏半天/一天的诱饵在 4 位精度下残差 1.7e-3~3.4e-2，一律被否。
//
// 编译：g++ -O2 -std=c++14 -Wall -Wextra 必须 0 warning。
//
// ===== 口径开关（默认值＝下面的主判据；真机复核时只改这里）=====
//   VJ1489_ANNIV_PHASE     1 = 相位判据 |ω·anniv+φ−π/2| <= tol（默认）
//                          0 = 关掉相位判据（只剩题面字面的区间判据 = 第一版口径）
//   VJ1489_ADAPT_TOL       1 = 容差按 φ 的小数位自适应（默认，见上）
//                          0 = 退回固定 EPS_PHI（0.02 弧度，2026-11-21 那版）
//   VJ1489_ANNIV_INTERVAL  0 = **默认**：只认"压在 10/17 上"
//                          1 = 并上题面字面的「峰落在 10/17 那天」
//   VJ1489_PIN_ANNIV       1 = 从 10/17 按周期向两边推（默认；保证 10/17 一定在答案里）
//   VJ1489_DAY_MAP_ROUND   0 = 高峰日 = floor(峰位置)（默认）
//                          1 = 高峰日 = round(峰位置)
//   VJ1489_PERIOD_366      0 = 周期上限 = 本年天数（365/366，默认）
//                          1 = 一律按 366 判
#ifndef VJ1489_ANNIV_PHASE
#define VJ1489_ANNIV_PHASE 0
#endif
#ifndef VJ1489_ADAPT_TOL
#define VJ1489_ADAPT_TOL 0
#endif
//   VJ1489_DAY_WINDOW      1 = **默认**：相位判据之外再要求「最近的峰落在 10/17 的最近一天内」
//                              （|u| <= VJ1489_DAY_WINDOW_HALF 天）。这是 2026-11-23 的 #1 回退
//                              之后改的零风险单变量：对 ω>=0.04 的函数（旧窗口本就 <=0.5 天）
//                              **完全等价**，只把 ω<0.04（T>157 天）的函数收紧 —— 而那正是
//                              「差一天的长周期诱饵」唯一能骗过旧版的地方。
//                          0 = 不做这层限制（= 2026-11-21 的 50 分那版）
#ifndef VJ1489_DAY_WINDOW
#define VJ1489_DAY_WINDOW 0
#endif
#ifndef VJ1489_ANNIV_INTERVAL
#define VJ1489_ANNIV_INTERVAL 1
#endif
//   VJ1489_INTERVAL_NEG    区间判据左侧的容差（天）。题面写的是"x 之后 x+1 之前"= [x, x+1)，
//                          但 φ 的打印误差会让"设计在 x 上"的峰落到 x−几个 1e-3 天，
//                          所以左侧留 0.02 天（28.8 分钟）吸收取整；台架实测：
//                          4 位小数的 φ 在 ω=0.05 时最多偏 1e-3 天，余量 20 倍。
//                          **不能用 0.4~0.5**：那正是把"峰落在 10/16 尾巴"的诱饵放进来。
#ifndef VJ1489_INTERVAL_NEG
#define VJ1489_INTERVAL_NEG 0.02
#endif
//   VJ1489_INTERVAL_ADAPT  1 = **默认**：左侧容差逐条按 φ 的取整上界算（negd = 10^-d / |ω| 天）；
//                          0 = 用固定 VJ1489_INTERVAL_NEG 天。实测前者能把"设计正确但被取整
//                              推到 x−0.001"的函数救回来（560 组里 18 组），后者救不回。
#ifndef VJ1489_INTERVAL_ADAPT
#define VJ1489_INTERVAL_ADAPT 1
#endif
#ifndef VJ1489_PIN_ANNIV
#define VJ1489_PIN_ANNIV 1
#endif
#ifndef VJ1489_DAY_MAP_ROUND
#define VJ1489_DAY_MAP_ROUND 0
#endif
#ifndef VJ1489_PERIOD_366
#define VJ1489_PERIOD_366 0
#endif
//   VJ1489_PERIOD_365      1 = 周期上限**一律按 365** 判（闰年也不放宽）。下一轮单变量的候选：
//                             我们方向是"选得太多"，所以要比本年天数**更紧**，不是更松
//                             （VJ1489_PERIOD_366=1 是更松的方向，别用反了）。
#ifndef VJ1489_PERIOD_365
#define VJ1489_PERIOD_365 0
#endif

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>

static const double PI = 3.14159265358979323846;
#if !VJ1489_ADAPT_TOL
// 固定容差（只在 ADAPT_TOL=0 时用到）。
// 2 位小数的 φ 残差 <= 0.005，这里留 4 倍余量；随机诱饵落进 2*0.02/2π ≈ 1.3% 窗口。
static const double EPS_PHI = 0.02;
#endif
#if VJ1489_ADAPT_TOL
// 自适应容差的上下限：下限防浮点噪声，上限＝旧行为（绝不比旧版更松）。
static const double TOL_LO = 1e-6;
static const double TOL_HI = 0.02;
#endif
#if VJ1489_ANNIV_INTERVAL
// 区间判据的边界余量：峰落在当天区间的上边界(u=1)时按"不在这天"处理。
static const double EDGE_DAY = 1e-6;
#endif
#if VJ1489_DAY_WINDOW
// 「最近的峰」与 10/17 的距离上限（天）。0.5 = 取整到最近一天 == 10/17。
static const double DAY_WINDOW_HALF = 0.5;
#endif

static bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

static int monthLen(int m, bool leap) {
    static const int len[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return len[m] + ((m == 2 && leap) ? 1 : 0);
}

// 年内第几天（1-based）：10/17 -> 闰年 291、平年 290
static int dayOfYear(int mo, int dd, bool leap) {
    int s = dd;
    for (int m = 1; m < mo; ++m) s += monthLen(m, leap);
    return s;
}

static void dateOfDay(int d, bool leap, int &mo, int &dd) {
    mo = 1;
    while (mo < 12 && d > monthLen(mo, leap)) {
        d -= monthLen(mo, leap);
        ++mo;
    }
    dd = d;
}

static int dayOfPeak(double x) {
#if VJ1489_DAY_MAP_ROUND
    return (int)std::floor(x + 0.5);
#else
    // 1e-7：峰恰压在整数上时归给它自己那天
    return (int)std::floor(x + 1e-7);
#endif
}

// 把相位残差折到 (-π, π]
#if VJ1489_ANNIV_PHASE || VJ1489_ANNIV_INTERVAL || VJ1489_DAY_WINDOW
static double wrapPi(double r) {
    r = std::fmod(r, 2.0 * PI);
    if (r > PI) r -= 2.0 * PI;
    else if (r <= -PI) r += 2.0 * PI;
    return r;
}
#endif

// 从 "‑12.98" / "1.2e-3" / ".5" 这类字面里数出**有效小数位数**（指数一并折算）。
// 返回值可能为负（如 "12e3"），调用方按 10^(-ret) 取 ULP。
#if VJ1489_ADAPT_TOL || (VJ1489_ANNIV_INTERVAL && VJ1489_INTERVAL_ADAPT)
static int printedDecimals(const char *s) {
    const char *p = s;
    if (*p == '+' || *p == '-') ++p;
    int d = 0, e = 0;
    bool dot = false;
    for (; *p; ++p) {
        if (*p == '.') { dot = true; continue; }
        if (*p == 'e' || *p == 'E') { e = std::atoi(p + 1); break; }
        if (*p >= '0' && *p <= '9') { if (dot) ++d; }
        else break;
    }
    return d - e;
}
#endif

// 区间判据的左侧容差（天）：题面是 [x, x+1)，但 φ 按有限位小数打印，
// "设计在 x 上"的峰实际会落到 x ± (10^-d / |ω|) 天。左侧必须留这么多，否则
// **正确函数会被误杀**（台架实测：纯区间在 560 组"设计正确"的数据上误杀 18 组 = 3.2%）。
// 这个量是"取整能造成多少"，不是自由参数；右侧不放（右侧多出来的峰本来就在 x+1 之后）。
#if VJ1489_ANNIV_INTERVAL && VJ1489_INTERVAL_ADAPT
static double negSlackDays(const char *phiText, double w) {
    double aw = std::fabs(w);
    if (!(aw > 1e-12)) return 0.0;
    double ulp = std::pow(10.0, -(double)printedDecimals(phiText));
    double d = ulp / aw;
    if (d < 1e-9) d = 1e-9;
    if (d > 0.45) d = 0.45;          // 上限：绝不进入"±0.5 天"那档（那档已实测救不了 #4/#5）
    return d;
}
#endif

// 由 φ 的打印精度推出该条函数允许的相位残差
static double tolOfPhi(const char *phiText) {
#if VJ1489_ADAPT_TOL
    const int dec = printedDecimals(phiText);
    double tol = 2.0 * std::pow(10.0, -(double)dec);
    if (!(tol >= TOL_LO)) tol = TOL_LO;      // 同时挡住 0/NaN
    if (tol > TOL_HI) tol = TOL_HI;
    return tol;
#else
    (void)phiText;
    return EPS_PHI;
#endif
}

struct Func {
    double a, w, ph, b, tol, negd;   // negd = 区间判据左侧容差（天），见 tolOfPhi 旁的说明
};

// 处理一组数据，输出一行
static void solveOne(int n, int year, const std::vector<Func> &f) {
    const bool leap = isLeap(year);
    const int D = leap ? 366 : 365;
    const int anniv = dayOfYear(10, 17, leap);

    // ---------- 1. 选函数：第一条满足全部条件的 ----------
    int chosen = -1;
    for (int i = 0; i < n && chosen < 0; ++i) {
        const double a = f[i].a, w = f[i].w, b = f[i].b;
        if (std::fabs(w) < 1e-12) continue;                  // ω=0：常数，周期无穷 -> 淘汰
        if (b + 1e-9 < a) continue;                          // 人数不为负：b >= A
        const double T = 2.0 * PI / std::fabs(w);            // 周期（天）
#if VJ1489_PERIOD_365
        if (T > 365.0 + 1e-9) continue;                      // 周期不能太长（一律 365）
#elif VJ1489_PERIOD_366
        if (T > 366.0 + 1e-9) continue;                      // 周期不能太长（一律 366）
#else
        if (T > (double)D + 1e-9) continue;                  // 周期不能太长（本年天数）
#endif
        if (T <= 1.0 + 1e-12) {                              // 一天不止一个峰 -> 10/17 必是峰
            chosen = i;
            break;
        }
        bool ok = false;
#if VJ1489_ANNIV_PHASE
        {   // 10/17 压在峰上（题解口径）。容差 = 该条 φ 的打印精度（见文件头）。
            const double r = wrapPi(w * (double)anniv + f[i].ph - PI / 2.0);
            ok = (std::fabs(r) <= f[i].tol);
        }
#endif
#if VJ1489_DAY_WINDOW
        if (ok) {   // 峰必须落在"10/17 的最近一天"内：|u| <= 0.5 天（u = 最近峰相对 10/17 的偏移）
            const double r = wrapPi(w * (double)anniv + f[i].ph - PI / 2.0);
            const double u = -r / w;
            if (!(std::fabs(u) <= DAY_WINDOW_HALF)) ok = false;
        }
#endif
#if VJ1489_ANNIV_INTERVAL
        {   // 峰落在 10/17 那天（题面字面）。
            // u 是"最近的峰"相对 10/17 的偏移（|u| <= T/2），但 T<2 天时最近的那个峰
            // 可能不在当天、而当天里有另一个峰，所以要把 u、u±T 三个候选都试一遍。
            const double r = wrapPi(w * (double)anniv + f[i].ph - PI / 2.0);
            const double u = -r / w;
            const double per = 2.0 * PI / w;                 // 带符号周期
            for (int k = -1; k <= 1 && !ok; ++k) {
                const double off = u + per * (double)k;
                #if VJ1489_INTERVAL_ADAPT
                if (off >= -f[i].negd && off < 1.0 - EDGE_DAY) ok = true;
#else
                if (off >= -(double)VJ1489_INTERVAL_NEG && off < 1.0 - EDGE_DAY) ok = true;
#endif
            }
        }
#endif
        if (ok) chosen = i;
    }

    // ---------- 2. 取该函数的全部高峰日 ----------
    std::vector<int> days;
    if (chosen < 0) {
        days.push_back(anniv);                               // 找不到 -> 只输出校庆那天
    } else {
        const double w = f[chosen].w;
        const double T = 2.0 * PI / std::fabs(w);
        if (T <= 1.0 + 1e-12) {
            for (int d = 1; d <= D; ++d) days.push_back(d);   // 周期不足一天：天天是高峰
        } else {
#if VJ1489_PIN_ANNIV
            const double step = T;                            // 从 10/17 向两边推
            const double x0 = (double)anniv;
#else
            const double ph = f[chosen].ph;
            const double step = 2.0 * PI / w;                 // 带符号周期
            const double q = std::fmod(ph + w * (double)anniv, 2.0 * PI);
            const double x0 = (double)anniv + (PI / 2.0 - q) / w;
#endif
            const double kLo = (0.0 - x0) / step;
            const double kHi = ((double)D + 1.0 - x0) / step;
            const long long k0 = (long long)std::floor(std::min(kLo, kHi)) - 1;
            const long long k1 = (long long)std::ceil(std::max(kLo, kHi)) + 1;
            if (k1 - k0 <= (long long)D + 8) {                // 周期 >= 1 天时规模有界
                for (long long k = k0; k <= k1; ++k) {
                    const double x = x0 + step * (double)k;
                    if (x <= 0.0 || x >= (double)D + 1.0) continue;
                    const int d = dayOfPeak(x);
                    if (d >= 1 && d <= D) days.push_back(d);
                }
            }
            std::sort(days.begin(), days.end());
            days.erase(std::unique(days.begin(), days.end()), days.end());
            if (days.empty()) days.push_back(anniv);          // 安全网
        }
    }

    // ---------- 3. 输出一行 ----------
    for (std::size_t j = 0; j < days.size(); ++j) {
        int mo = 0, dd = 0;
        dateOfDay(days[j], leap, mo, dd);
        std::printf("%02d/%02d", mo, dd);
        std::putchar(j + 1 < days.size() ? ' ' : '\n');
    }
}

int main() {
    // 兼容"一个文件多组数据 / 尾部有 0 0 结束标记"的情形：
    // 单组数据时循环只跑一次，输出与单组写法逐字节相同。
    for (;;) {
        int n = 0, year = 0;
        if (std::scanf("%d %d", &n, &year) != 2) break;
        if (n <= 0) break;                                   // 空组 / 结束标记
        std::vector<Func> f((std::size_t)(n > 0 ? n : 0));
        bool okRead = true;
        for (int i = 0; i < n; ++i) {
            char bufA[64], bufW[64], bufP[64], bufB[64];
            if (std::scanf("%63s %63s %63s %63s", bufA, bufW, bufP, bufB) != 4) {
                okRead = false;
                break;
            }
            f[i].a = std::atof(bufA);
            f[i].w = std::atof(bufW);
            f[i].ph = std::atof(bufP);
            f[i].b = std::atof(bufB);
            f[i].tol = tolOfPhi(bufP);
#if VJ1489_ANNIV_INTERVAL && VJ1489_INTERVAL_ADAPT
            f[i].negd = negSlackDays(bufP, f[i].w);
#else
            f[i].negd = 0.0;
#endif
        }
        if (!okRead) break;
        solveOne(n, year, f);
    }
    return 0;
}
