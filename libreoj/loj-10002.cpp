// LOJ 10002 「一本通 1.1 例 3」喷水装置   (原题: UVa 10382 Watering Grass)
//
// 题意: 长 L、宽 W 的草坪, 喷头都装在中心线上(离上下两边各 W/2),
//       给出每个喷头的横坐标 x 和半径 r。问最少开几个喷头能浇灌整块草坪,
//       无解输出 -1。输入多组 (第一行 T)。n <= 15000。
//
// 建模(区间覆盖):
//   以中心线为 x 轴, 草坪是 0 <= x <= L, |y| <= W/2 的矩形。
//   半径 r、圆心 (x,0) 的圆能碰到矩形区域 <=> 竖直方向够得着 |y| = W/2,
//   即 r > W/2 (r <= W/2 时 d <= 0, 该喷头永远盖不满宽度, 直接丢弃)。
//   满足时圆被草坪"切"出来的可浇灌部分在中心线上投影为
//       [x - d, x + d],  d = sqrt(r^2 - (W/2)^2)
//   (因为要覆盖整块草坪, 每个横坐标处必须从 y=-W/2 一直到 y=+W/2 都盖到,
//    而圆在该横坐标的竖直半高 >= W/2 恰好等价于 |x' - x| <= d。)
//   于是问题化为: 用最少的区间覆盖线段 [0, L]。
//
// 算法(贪心, O(n log n)):
//   按左端点升序排序; 维护已覆盖前缀 covered(下标从 0 起, 初值 0)。
//   每一轮在所有 l <= covered 的区间里取 r 最大的那个, 把 covered 推到该 r,
//   计数 +1; 若这一轮推不动(没有区间能接上, 或最远也就到 covered),
//   则无法继续, 判 -1。排序保证每个区间只会被扫描一次。
//   正确性: 任何最优解的第一个区间都可用"能接上且右端点最远"替换而不变差,
//   归纳即得贪心最优。
//
// 精度: 端点含 sqrt, 用 long double 计算; 比较时取 EPS = 1e-9 仅用于容纳
//       浮点舍入误差(不用于"夹紧"数值), 不会改变除舍入边界外的任何判定。
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <vector>

namespace {

struct Interval {
    long double l;
    long double r;
};

bool byLeftEndpoint(const Interval &a, const Interval &b) {
    return a.l < b.l;
}

// 带缓冲的整数读入: 输入最多 15000*T 个整数, 逐字符读比 scanf 稳。
class FastInput {
public:
    explicit FastInput(std::FILE *fp) : fp_(fp), pos_(0), len_(0) {}

    // 读一个整数, 成功返回 true, 文件结束返回 false。
    bool readInt(long long &out) {
        int ch = nextChar();
        while (ch != EOF && (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t')) {
            ch = nextChar();
        }
        if (ch == EOF) return false;
        bool negative = false;
        if (ch == '-') {
            negative = true;
            ch = nextChar();
        } else if (ch == '+') {
            ch = nextChar();
        }
        long long value = 0;
        while (ch >= '0' && ch <= '9') {
            value = value * 10 + (ch - '0');
            ch = nextChar();
        }
        out = negative ? -value : value;
        return true;
    }

private:
    int nextChar() {
        if (pos_ >= len_) {
            len_ = std::fread(buf_, 1, sizeof buf_, fp_);
            pos_ = 0;
            if (len_ == 0) return EOF;
        }
        return static_cast<int>(static_cast<unsigned char>(buf_[pos_++]));
    }

    std::FILE *fp_;
    std::size_t pos_;
    std::size_t len_;
    unsigned char buf_[1 << 16];
};

}  // namespace

int main() {
    FastInput in(stdin);

    long long testCases = 0;
    if (!in.readInt(testCases)) return 0;

    // 浮点比较容差: 只吸收 sqrt 的舍入误差, 不做任何数值夹紧。
    const long double EPS = 1e-9L;

    std::vector<Interval> segs;
    segs.reserve(15005);

    while (testCases-- > 0) {
        long long n = 0, L = 0, W = 0;
        if (!in.readInt(n) || !in.readInt(L) || !in.readInt(W)) break;

        const long double halfW = static_cast<long double>(W) / 2.0L;
        segs.clear();

        for (long long k = 0; k < n; ++k) {
            long long x = 0, r = 0;
            if (!in.readInt(x) || !in.readInt(r)) break;
            // r <= W/2 时竖直方向够不到草坪上下边界, 这个喷头无效。
            if (2 * r <= W) continue;
            const long double rf = static_cast<long double>(r);
            const long double d = std::sqrt(rf * rf - halfW * halfW);  // > 0
            Interval cur;
            cur.l = static_cast<long double>(x) - d;
            cur.r = static_cast<long double>(x) + d;
            segs.push_back(cur);
        }

        std::sort(segs.begin(), segs.end(), byLeftEndpoint);

        const long double target = static_cast<long double>(L);
        const int m = static_cast<int>(segs.size());
        long double covered = 0.0L;
        int used = 0;
        int idx = 0;
        bool possible = true;

        while (covered < target - EPS) {
            long double reach = covered;
            while (idx < m && segs[idx].l <= covered + EPS) {
                if (segs[idx].r > reach) reach = segs[idx].r;
                ++idx;
            }
            if (reach <= covered + EPS) {  // 接不上了
                possible = false;
                break;
            }
            covered = reach;
            ++used;
        }

        std::printf("%d\n", possible ? used : -1);
    }

    return 0;
}
