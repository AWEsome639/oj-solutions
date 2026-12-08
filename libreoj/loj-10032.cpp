// LOJ #10032 是「题目详见 LOJ #2653」的重定向页（submittable:false）。
// 真实题面：LOJ #2653 「POI2007 R2」山峰和山谷 Ridges and Valleys
//
// 题意：n*n 网格（n<=1000），两格有公共顶点即相邻（8 连通）。
//   高度全部相同的连通块称为一个“块类”。
//   若块类四周（相邻但不属于该块）所有格子高度都严格小于它 => 山峰。
//   若块类四周所有格子高度都严格大于它          => 山谷。
//   整张图高度全同时，整张图既是山峰也是山谷。
// 输出山峰数 山谷数。
//
// 做法：对每个未访问格子做同高度 8 连通 flood fill，
//       顺带记录块外邻居里“是否存在更高 / 是否存在更低”，最后计数。
// 复杂度 O(n^2)，内存 O(n^2)（约 9 MB，满足 32 MB 限制）。

#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 1000;
const int MAXV = MAXN * MAXN;   // 1,000,000

int  g[MAXV];          // 每个格子的高度
unsigned char seen[MAXV];  // 0 = 未访问（显式 memset，见下）
int  que[MAXV];        // flood fill 的手写队列

// 64 KB 缓冲的快速读入，避免把整个输入（最多约 11 MB）读进内存。
class FastIn {
public:
    FastIn() : pos_(0), len_(0) {}

    bool nextInt(int &out) {
        int c = getByte();
        while (c >= 0 && c <= ' ') c = getByte();
        if (c < 0) return false;
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = getByte();
            if (c < 0) return false;
        }
        long long v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = getByte();
        }
        out = static_cast<int>(neg ? -v : v);
        return true;
    }

private:
    int getByte() {
        if (pos_ == len_) {
            len_ = static_cast<int>(std::fread(buf_, 1, sizeof buf_, stdin));
            pos_ = 0;
            if (len_ <= 0) { len_ = 0; return -1; }
        }
        return static_cast<int>(buf_[pos_++]);
    }

    unsigned char buf_[1 << 16];
    int pos_;
    int len_;
};

}  // namespace

int main() {
    FastIn in;

    int n = 0;
    if (!in.nextInt(n)) {
        std::fprintf(stderr, "fatal: empty input\n");
        return 1;
    }
    if (n <= 0 || n > MAXN) {
        // 题面保证 2 <= n <= 1000；越界不做静默截断，明确报错退出。
        std::fprintf(stderr, "fatal: n=%d out of range [1,%d]\n", n, MAXN);
        return 1;
    }

    const int total = n * n;
    for (int i = 0; i < total; ++i) {
        if (!in.nextInt(g[i])) {
            // 输入被截断：不猜测、不补零，明确报错退出。
            std::fprintf(stderr, "fatal: truncated input at cell %d of %d\n", i, total);
            return 1;
        }
    }

    // 静态数组若依赖“非零哨兵”判断未访问会死循环；
    // 这里每次都把 seen 显式清成 0，保证多次运行/多组输入都从干净状态开始。
    std::memset(seen, 0, static_cast<size_t>(total));

    long long peaks = 0;
    long long valleys = 0;

    for (int s = 0; s < total; ++s) {
        if (seen[s]) continue;

        const int h = g[s];
        int head = 0;
        int tail = 0;
        que[tail++] = s;
        seen[s] = 1;

        bool hasHigher = false;   // 块外是否存在更高的邻居
        bool hasLower  = false;   // 块外是否存在更低的邻居

        while (head < tail) {
            const int u  = que[head++];
            const int ui = u / n;
            const int uj = u - ui * n;

            for (int di = -1; di <= 1; ++di) {
                const int vi = ui + di;
                if (vi < 0 || vi >= n) continue;
                for (int dj = -1; dj <= 1; ++dj) {
                    if (di == 0 && dj == 0) continue;
                    const int vj = uj + dj;
                    if (vj < 0 || vj >= n) continue;

                    const int v = vi * n + vj;
                    if (g[v] == h) {
                        if (!seen[v]) { seen[v] = 1; que[tail++] = v; }
                    } else if (g[v] > h) {
                        hasHigher = true;
                    } else {
                        hasLower = true;
                    }
                }
            }
        }

        // 四周没有更高的 => 山峰；四周没有更低的 => 山谷。
        // 整张图高度全同时两者都不成立，于是山峰、山谷各计 1，符合题面特例。
        if (!hasHigher) ++peaks;
        if (!hasLower)  ++valleys;
    }

    std::printf("%lld %lld\n", peaks, valleys);
    return 0;
}
