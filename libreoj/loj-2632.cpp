// LOJ #10026 「一本通 1.4 例 1」电路维修（正文指向 LOJ #2632 BalticOI 2011 Day1
// Switch the Lamp On / 打开灯泡，本题本身关闭提交）。
// 建图：把 (N+1)x(M+1) 个格点当结点，每块瓷砖贡献两条可走的对角线。
//   '\' 连通 (r,c)-(r+1,c+1)；'/' 连通 (r,c+1)-(r+1,c)。
// 沿着瓷砖已有的导线走代价 0，需要把该瓷砖旋转 90 度才能走则代价 1。
// 由于边权只有 0/1，用 0-1 BFS（双端队列）求最短路；不可达输出 NO SOLUTION。
#include <cstdio>
#include <vector>

namespace {

const int INF = 0x3f3f3f3f;

// 手写双端队列（cap 恒为 2 的幂，下标用掩码取模）。
// 需要 push/pop 两端，标准库 deque 也能做，这里用数组换取常数。
class Deque {
public:
    Deque() : buf_(), cap_(0), mask_(0), head_(0), tail_(0), cnt_(0) {}
    void Init(unsigned want) {
        cap_ = 1;
        while (cap_ < want) cap_ <<= 1;
        mask_ = cap_ - 1;
        buf_.assign(cap_, 0);
        head_ = tail_ = cnt_ = 0;
    }
    void PushFront(int v) {
        if (cnt_ == cap_) Grow();
        head_ = (head_ - 1u) & mask_;
        buf_[head_] = v;
        ++cnt_;
    }
    void PushBack(int v) {
        if (cnt_ == cap_) Grow();
        buf_[tail_] = v;
        tail_ = (tail_ + 1u) & mask_;
        ++cnt_;
    }
    int Front() const { return buf_[head_]; }
    void PopFront() {
        head_ = (head_ + 1u) & mask_;
        --cnt_;
    }
    bool Empty() const { return cnt_ == 0; }

private:
    void Grow() {
        unsigned ncap = cap_ << 1;
        unsigned nmask = ncap - 1;
        std::vector<int> nb(ncap, 0);
        for (unsigned i = 0; i < cnt_; ++i) nb[i] = buf_[(head_ + i) & mask_];
        buf_.swap(nb);
        cap_ = ncap;
        mask_ = nmask;
        head_ = 0;
        tail_ = cnt_;
    }
    std::vector<int> buf_;
    unsigned cap_, mask_, head_, tail_, cnt_;
};

void Relax(Deque &dq, std::vector<int> &dist, int u, int nd, int w) {
    if (nd < dist[(size_t)u]) {
        dist[(size_t)u] = nd;
        if (w == 0) {
            dq.PushFront(u);
        } else {
            dq.PushBack(u);
        }
    }
}

}  // namespace

int main() {
    // 一次读完全部输入，避免逐字符 getchar 的开销。
    std::vector<char> in;
    {
        char tmp[1 << 16];
        size_t got;
        while ((got = fread(tmp, 1, sizeof(tmp), stdin)) > 0) {
            in.insert(in.end(), tmp, tmp + got);
        }
    }
    const size_t len = in.size();

    // 解析两个正整数 N、M。
    size_t pos = 0;
    long long dim[2] = {0, 0};
    for (int k = 0; k < 2; ++k) {
        while (pos < len && (in[pos] < '0' || in[pos] > '9')) ++pos;
        long long val = 0;
        bool any = false;
        while (pos < len && in[pos] >= '0' && in[pos] <= '9') {
            val = val * 10 + (in[pos] - '0');
            ++pos;
            any = true;
        }
        if (!any) {
            return 0;  // 输入不足以给出 N、M
        }
        dim[k] = val;
    }
    const long long n = dim[0];
    const long long m = dim[1];
    if (n <= 0 || m <= 0) return 0;

    // 收集瓷砖字符（只认 '\' 与 '/'，其它空白一律跳过）。
    std::vector<char> g;
    g.reserve((size_t)(n * m));
    for (size_t i = pos; i < len && (long long)g.size() < n * m; ++i) {
        if (in[i] == '\\' || in[i] == '/') g.push_back(in[i]);
    }
    if ((long long)g.size() < n * m) {
        g.resize((size_t)(n * m), '\\');  // 输入残缺时补默认值，保证不越界
    }

    // 结点 (r,c) -> r*(M+1)+c，r in [0,N]，c in [0,M]。
    const long long w = m + 1;
    const size_t total = (size_t)((n + 1) * w);
    std::vector<int> dist(total, INF);
    Deque dq;
    dq.Init(1024);

    dist[0] = 0;
    dq.PushBack(0);

    while (!dq.Empty()) {
        const int v = dq.Front();
        dq.PopFront();
        const int d = dist[(size_t)v];
        const long long r = (long long)v / w;
        const long long c = (long long)v % w;

        // (r,c) -> (r+1,c+1)，走的是瓷砖 (r,c)，'\' 免费
        if (r < n && c < m) {
            const int wgt = (g[(size_t)(r * m + c)] == '\\') ? 0 : 1;
            Relax(dq, dist, (int)(v + w + 1), d + wgt, wgt);
        }
        // (r,c) -> (r-1,c-1)，走的是瓷砖 (r-1,c-1)，'\' 免费
        if (r > 0 && c > 0) {
            const int wgt = (g[(size_t)((r - 1) * m + (c - 1))] == '\\') ? 0 : 1;
            Relax(dq, dist, (int)(v - w - 1), d + wgt, wgt);
        }
        // (r,c) -> (r-1,c+1)，走的是瓷砖 (r-1,c)，'/' 免费
        if (r > 0 && c < m) {
            const int wgt = (g[(size_t)((r - 1) * m + c)] == '/') ? 0 : 1;
            Relax(dq, dist, (int)(v - w + 1), d + wgt, wgt);
        }
        // (r,c) -> (r+1,c-1)，走的是瓷砖 (r,c-1)，'/' 免费
        if (r < n && c > 0) {
            const int wgt = (g[(size_t)(r * m + (c - 1))] == '/') ? 0 : 1;
            Relax(dq, dist, (int)(v + w - 1), d + wgt, wgt);
        }
    }

    const int ans = dist[(size_t)(n * w + m)];
    if (ans >= INF) {
        std::printf("NO SOLUTION\n");
    } else {
        std::printf("%d\n", ans);
    }
    return 0;
}
