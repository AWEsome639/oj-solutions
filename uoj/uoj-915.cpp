// UOJ #915 【CSP-S 2024】超速检测
// 标准 IO，非交互，非 SPJ；不需要 checker / grader。
//
// 记 v(p) 为车在位置 p 处的瞬时速度平方：v^2 + 2a(p-d)。
// 车只可能在 [d, min(L, d + v^2/(-2a))]（a<0 时后者为停车点）上被观测。
// 判定超速为严格 v(p) > V^2，全程用整数 (long long) 精确比较，无浮点误差。
// 对每辆车，被判定超速的测速仪下标集合是一个连续区间 [l, r]：
//   a = 0：v^2 与 p 无关，要么全中要么全不中；
//   a > 0：随 p 单调递增；
//   a < 0：随 p 单调递减。
// 且 v(p) > V^2 >= 1 已蕴含 p 在停车点之前，故只需再要求 p >= d。
//
// 第一问：区间非空的车辆数。
// 第二问：每个非空区间至少要留一个测速仪（区间选点覆盖）。按 r 升序贪心，
//         若当前区间的 l 大于已选最后一点，则选它的 r；最少保留数 cnt，答案 m - cnt。
#include <cstdio>
#include <algorithm>

static const int MAXN = 100005;

namespace io {
static const int BUFSZ = 1 << 20;
static char buf[BUFSZ];
static size_t len = 0, pos = 0;
static inline int gc() {
    if (pos == len) {
        len = fread(buf, 1, BUFSZ, stdin);
        pos = 0;
        if (len == 0) return -1;
    }
    return (unsigned char)buf[pos++];
}
static bool readInt(long long &out) {
    int c;
    do {
        c = gc();
        if (c == -1) return false;
    } while (c != '-' && (c < '0' || c > '9'));
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = neg ? -x : x;
    return true;
}
} // namespace io

struct Interval {
    int l, r;
};

static long long dArr[MAXN], vArr[MAXN], aArr[MAXN];
static int pos_[MAXN];
static Interval iv[MAXN];

static inline bool cmpR(const Interval &x, const Interval &y) {
    if (x.r != y.r) return x.r < y.r;
    return x.l < y.l;
}

int main() {
    long long T;
    if (!io::readInt(T)) return 0;
    while (T-- > 0) {
        long long n, m, L, V;
        io::readInt(n); io::readInt(m); io::readInt(L); io::readInt(V);
        (void)L;
        int ni = (int)n, mi = (int)m;
        for (int i = 0; i < ni; ++i) {
            io::readInt(dArr[i]); io::readInt(vArr[i]); io::readInt(aArr[i]);
        }
        for (int j = 0; j < mi; ++j) {
            long long x = 0;
            io::readInt(x);
            pos_[j] = (int)x;
        }

        const long long V2 = V * V;
        int cntCars = 0;   // 第一问
        int cntIv = 0;     // 需要覆盖的区间数

        for (int i = 0; i < ni; ++i) {
            const long long d = dArr[i], v = vArr[i], a = aArr[i];
            // 第一个 p >= d 的下标
            int lo = (int)(std::lower_bound(pos_, pos_ + mi, (int)d) - pos_);
            if (lo >= mi) continue;  // 车驶入后没有任何测速仪

            int l = -1, r = -1;
            if (a == 0) {
                if (v * v > V2) { l = lo; r = mi - 1; }
            } else if (a > 0) {
                // v(p) 单调递增：找最小 j 使 v^2 + 2a(p_j-d) > V2
                int L2 = lo, R2 = mi;  // 答案在 [lo, mi)
                while (L2 < R2) {
                    int mid = L2 + ((R2 - L2) >> 1);
                    long long sp2 = v * v + 2LL * a * ((long long)pos_[mid] - d);
                    if (sp2 > V2) R2 = mid;
                    else L2 = mid + 1;
                }
                if (L2 < mi) { l = L2; r = mi - 1; }
            } else {
                // v(p) 单调递减：找最大 j 使 v^2 + 2a(p_j-d) > V2
                if (v * v + 2LL * a * ((long long)pos_[lo] - d) > V2) {
                    int L2 = lo, R2 = mi - 1;
                    int ans = lo;
                    while (L2 <= R2) {
                        int mid = L2 + ((R2 - L2) >> 1);
                        long long sp2 = v * v + 2LL * a * ((long long)pos_[mid] - d);
                        if (sp2 > V2) { ans = mid; L2 = mid + 1; }
                        else R2 = mid - 1;
                    }
                    l = lo; r = ans;
                }
            }

            if (l >= 0 && l <= r) {
                ++cntCars;
                iv[cntIv].l = l;
                iv[cntIv].r = r;
                ++cntIv;
            }
        }

        std::sort(iv, iv + cntIv, cmpR);
        int keep = 0;
        int last = -1;
        for (int k = 0; k < cntIv; ++k) {
            if (iv[k].l > last) {
                ++keep;
                last = iv[k].r;
            }
        }

        printf("%d %d\n", cntCars, mi - keep);
    }
    return 0;
}
