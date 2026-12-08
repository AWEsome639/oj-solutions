// LibreOJ #10013 「一本通 1.2 例 3」曲线
//
// 题意：F(x) = max_{i=1..n} (a_i * x^2 + b_i * x + c_i)，求 F 在 [0, 1000] 上的
//       最小值，输出四位小数（四舍五入）。T 组数据。
//
// 为什么可以用三分：题面保证 a_i >= 0，故每个 S_i 都是凸函数（a_i = 0 时退化为
// 一次或常数，仍然凸）；凸函数的逐点上确界仍是凸函数，因此 F 在 [0, 1000] 上
// 单峰（凸），三分法适用，且极小点必落在保留区间内。
//
// 精度：每轮把区间缩到 2/3。100 轮后区间宽 1000*(2/3)^100 ≈ 2.5e-15，
// 已低于 double 在该量级的分辨率；又 |F'| <= 2*100*1000 + 5000 = 205000，
// 故极值点定位误差带来的函数值误差远小于 1e-4 的输出精度。
//
// 复杂度：O(T * n * 100)，最坏 T=10、n=1e5 时约 2e8 次乘加。

#include <cstdio>
#include <cstdlib>

namespace {

const int MAXN = 100000;  // 1 <= n <= 1e5

// 三组系数放全局数组：避免每组数据重复分配，也不占栈。
double A[MAXN], B[MAXN], C[MAXN];
int N = 0;

// 逐字符的整数读入。输入最多约 3e6 个数，用 fread 缓冲比 scanf 快很多。
class Scanner {
public:
    explicit Scanner(std::FILE *f) : fp_(f), len_(0), pos_(0) {}

    bool readInt(int &out) {
        int c = nextChar();
        while (c >= 0 && c != '-' && (c < '0' || c > '9')) c = nextChar();
        if (c < 0) return false;  // 输入结束
        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = nextChar();
        }
        long long v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = nextChar();
        }
        out = static_cast<int>(v) * sign;  // |读入值| <= 1e5 量级，int 足够
        return true;
    }

private:
    int nextChar() {
        if (pos_ == len_) {
            len_ = static_cast<int>(std::fread(buf_, 1, BUFSZ, fp_));
            pos_ = 0;
            if (len_ <= 0) return -1;
        }
        return static_cast<unsigned char>(buf_[pos_++]);
    }

    static const int BUFSZ = 1 << 16;
    std::FILE *fp_;
    char buf_[BUFSZ];
    int len_;
    int pos_;
};

// F(x) = max_i (a_i x^2 + b_i x + c_i)
inline double valueAt(double x) {
    const double x2 = x * x;
    double best = A[0] * x2 + B[0] * x + C[0];
    for (int i = 1; i < N; ++i) {
        const double v = A[i] * x2 + B[i] * x + C[i];
        if (v > best) best = v;
    }
    return best;
}

// 一次扫描同时求出 F(x1) 与 F(x2)。三分每轮正好要两个点，合成一遍可以少扫
// 一半内存（系数数组本身是热点），结果与分两次调用 valueAt 逐位相同。
inline void valuePair(double x1, double x2, double &r1, double &r2) {
    const double s1 = x1 * x1, s2 = x2 * x2;
    double b1 = A[0] * s1 + B[0] * x1 + C[0];
    double b2 = A[0] * s2 + B[0] * x2 + C[0];
    for (int i = 1; i < N; ++i) {
        const double a = A[i], b = B[i], c = C[i];
        const double u1 = a * s1 + b * x1 + c;
        const double u2 = a * s2 + b * x2 + c;
        if (u1 > b1) b1 = u1;
        if (u2 > b2) b2 = u2;
    }
    r1 = b1;
    r2 = b2;
}

}  // namespace

int main() {
    Scanner in(stdin);
    int T = 0;
    if (!in.readInt(T)) return 0;

    for (int tc = 0; tc < T; ++tc) {
        if (!in.readInt(N)) break;
        for (int i = 0; i < N; ++i) {
            int a = 0, b = 0, c = 0;
            in.readInt(a);
            in.readInt(b);
            in.readInt(c);
            A[i] = static_cast<double>(a);
            B[i] = static_cast<double>(b);
            C[i] = static_cast<double>(c);
        }

        // 三分法求凸函数 F 在 [0, 1000] 上的极小点
        double lo = 0.0, hi = 1000.0;
        for (int it = 0; it < 100; ++it) {
            const double m1 = lo + (hi - lo) / 3.0;
            const double m2 = hi - (hi - lo) / 3.0;
            double f1 = 0.0, f2 = 0.0;
            valuePair(m1, m2, f1, f2);
            if (f1 < f2) {
                hi = m2;  // 极小点在 [lo, m2]
            } else {
                lo = m1;  // 极小点在 [m1, hi]
            }
        }

        double ans = valueAt(lo + (hi - lo) * 0.5);
        // printf 会把 -0.0 打成 "-0.0000"；-0.0 == 0.0 成立，赋值即得正零。
        if (ans == 0.0) ans = 0.0;

        std::printf("%.4f\n", ans);
    }
    return 0;
}
