// UOJ #570 【CSP-S 2020】儒略日 (Julian Day)
// 标准输出题（非交互、非 SPJ）。Q <= 1e5，r <= 1e9（第 10 个点年份答案 <= 1e9，故 r 需 64 位）。
// 做法：儒略日 0 = 天文纪年 -4712 年（=公元前 4713 年）1 月 1 日正午。
//   1582-10-04（含）以前用儒略历（天文年 y 为 4 的倍数即闰年），
//   1582-10-15（含）以后用格里高利历，中间 10 天（10-05..10-14）不存在，日数无缝衔接。
//   先对「该年 1 月 1 日对应的儒略日」二分出年份，再在年内逐月扣减得到月日。
#include <cstdio>

typedef long long ll;

// 1582-10-04（儒略历）的儒略日号
static const ll JULIAN_LAST = 2299160LL;
// 1582-10-15（格里高利历）的儒略日号
static const ll GREG_1582_FIRST = 2299161LL;
// 1583-01-01（格里高利历）的儒略日号
static const ll GREG_1583_FIRST = 2299239LL;

static const int MONTH_LEN[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// 天文纪年下儒略历闰年：y % 4 == 0（y 可为负，负数取余为 0 的判据依然成立）
static inline bool isJulianLeap(ll y) { return y % 4 == 0; }

// 格里高利历闰年：400 的倍数，或 4 的倍数且不是 100 的倍数
static inline bool isGregLeap(ll y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static inline int monthLen(int m, bool leap) {
    return MONTH_LEN[m - 1] + ((m == 2 && leap) ? 1 : 0);
}

// 儒略历：天文年 y 的 1 月 1 日距儒略日 0 的天数（y >= -4712）
// 推导：365*(y+4712) + 闰年个数，闰年个数 = floor((y-1)/4) - floor(-4713/4)
//       = floor((y-1)/4) + 1179 = floor((y+4715)/4)（y >= -4712 时分子非负，可直接整除）
static inline ll julianYearStart(ll y) {
    return 365LL * (y + 4712LL) + (y + 4715LL) / 4LL;
}

// 格里高利历：天文年 y（y >= 1583）的 1 月 1 日距儒略日 0 的天数
static inline ll gregYearStart(ll y) {
    ll n = y - 1583LL;
    ll ym1 = y - 1LL;
    // [1583, y-1] 内的闰年数 = 4 的倍数 - 100 的倍数 + 400 的倍数
    ll leaps = (ym1 / 4LL - 395LL) - (ym1 / 100LL - 15LL) + (ym1 / 400LL - 3LL);
    return GREG_1583_FIRST + 365LL * n + leaps;
}

int main() {
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    for (int qi = 0; qi < Q; ++qi) {
        ll r;
        if (scanf("%lld", &r) != 1) return 0;

        if (r <= JULIAN_LAST) {
            // ---- 儒略历部分：年份范围 [-4712, 1582] ----
            ll lo = -4712LL, hi = 1582LL;
            while (lo < hi) {
                ll mid = lo + (hi - lo + 1) / 2;
                if (julianYearStart(mid) <= r) lo = mid; else hi = mid - 1;
            }
            ll y = lo;
            ll off = r - julianYearStart(y);
            bool leap = isJulianLeap(y);
            int m = 1;
            while (m < 12 && off >= (ll)monthLen(m, leap)) {
                off -= (ll)monthLen(m, leap);
                ++m;
            }
            ll day = off + 1;
            if (y >= 1) printf("%lld %d %lld\n", day, m, y);
            else printf("%lld %d %lld BC\n", day, m, 1 - y);
        } else if (r < GREG_1583_FIRST) {
            // ---- 1582-10-15 .. 1582-12-31 ----
            ll off = r - GREG_1582_FIRST;  // 0 = 10-15
            int m, day;
            if (off < 17) { m = 10; day = (int)off + 15; }
            else if (off < 47) { m = 11; day = (int)(off - 17) + 1; }
            else { m = 12; day = (int)(off - 47) + 1; }
            printf("%d %d 1582\n", day, m);
        } else {
            // ---- 格里高利历部分（y >= 1583）----
            // 上界：年长 >= 365 天，故答案年份 <= 1583 + r/365 + 2
            ll lo = 1583LL, hi = 1583LL + r / 365LL + 2LL;
            while (lo < hi) {
                ll mid = lo + (hi - lo + 1) / 2;
                if (gregYearStart(mid) <= r) lo = mid; else hi = mid - 1;
            }
            ll y = lo;
            ll off = r - gregYearStart(y);
            bool leap = isGregLeap(y);
            int m = 1;
            while (m < 12 && off >= (ll)monthLen(m, leap)) {
                off -= (ll)monthLen(m, leap);
                ++m;
            }
            printf("%lld %d %lld\n", off + 1, m, y);
        }
    }
    return 0;
}
